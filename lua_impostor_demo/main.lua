-- =============================================================================
-- "Among BDI" — Reverse Among Us (Single-Player Social Stealth)
-- Powered by VEsNA-ProC++ (pure C++17) running in Lua (LÖVE2D + LuaJIT FFI)!
--   • [Hold SPACE] near Terminal = Sabotage (3 to Win!)
--   • [F] near Terminal in sight = Fake Task -> Build Alibi (refuses FIPA gossip!)
--   • [E] near Witness           = Distract / Fake Alibi before they report!
--   • [Q]                        = Blackout (shrinks vision cones for 5s!)
--   • Buddy System               = Suspicious BDI crewmates stick together!
-- =============================================================================

local ffi = require("ffi")

ffi.cdef[[
    void vesna_init();
    void vesna_shutdown();
    double vesna_step_all(int cycles);
    void vesna_post_goal(const char* agent_name, const char* goal, const char* arg);
    int vesna_has_suspect(const char* agent_name);
    int vesna_has_alibi(const char* agent_name);
    int vesna_count_suspects();
    int vesna_poll_action(char* out_agent, char* out_action, char* out_arg, int buf_size);
]]

local lib_path = love.filesystem.getSource() .. "/libvesna_impostor.so"
local vesna = ffi.load(lib_path)

local BUF_SIZE = 256
local buf_agent  = ffi.new("char[?]", BUF_SIZE)
local buf_action = ffi.new("char[?]", BUF_SIZE)
local buf_arg    = ffi.new("char[?]", BUF_SIZE)

local rooms = {
    { id = "reactor",    name = "REACTOR",    x = 220,  y = 200, w = 260, h = 175, color = {0.26, 0.64, 0.94} },
    { id = "medbay",     name = "MEDBAY",     x = 220,  y = 480, w = 260, h = 175, color = {0.24, 0.80, 0.56} },
    { id = "navigation", name = "NAVIGATION", x = 1040, y = 200, w = 260, h = 175, color = {0.66, 0.48, 0.96} },
    { id = "cafeteria",  name = "CAFETERIA",  x = 640,  y = 355, w = 290, h = 205, color = {0.92, 0.64, 0.24} },
}

local waypoints = {
    { x = 220,  y = 200 }, { x = 220,  y = 480 }, { x = 1040, y = 200 },
    { x = 640,  y = 355 }, { x = 640,  y = 185 }, { x = 640,  y = 530 }, { x = 1040, y = 475 },
}

local terminals = {}
local crew = {}
local player = {}
local fipa_beams = {}
local last_usec = 0.0
local step_timer = 0.0
local sabotaged_count = 0
local suspect_count = 0
local blackout_timer = 0.0
local blackout_cd = 0.0
local status_text = ""
local game_state = "PLAYING" -- PLAYING | WON | LOST
local font_big, font_med, font_small

local function dist(x1, y1, x2, y2)
    return math.sqrt((x1 - x2)^2 + (y1 - y2)^2)
end

local function add_beam(from_id, to_id, text, color)
    table.insert(fipa_beams, { from = from_id, to = to_id, text = text, color = color, t = 2.8, max_t = 2.8 })
end

local function pick_random_waypoint(curr_x, curr_y)
    for _ = 1, 6 do
        local wp = waypoints[math.random(1, #waypoints)]
        if dist(curr_x, curr_y, wp.x, wp.y) > 150 then
            return wp.x + math.random(-35, 35), wp.y + math.random(-30, 30)
        end
    end
    return 640, 355
end

local function reset_game()
    math.randomseed(os.time())
    vesna.vesna_init()
    fipa_beams = {}
    sabotaged_count = 0
    suspect_count = 0
    blackout_timer = 0.0
    blackout_cd = 0.0
    step_timer = 0.10
    game_state = "PLAYING"
    status_text = "Sabotage 3 Terminals [Hold SPACE] · Build Alibi [F] · Blackout [Q] · Watch out: suspicious crewmates buddy up!"

    terminals = {
        { id = "reactor",    label = "Reactor Core",   x = 155,  y = 165, progress = 0, done = false },
        { id = "medbay",     label = "Medbay Scanner", x = 155,  y = 515, progress = 0, done = false },
        { id = "navigation", label = "Nav Console",    x = 1105, y = 165, progress = 0, done = false },
    }

    crew = {
        alpha = { id = "alpha", name = "Alpha", x = 310,  y = 215, tx = 640,  ty = 185, angle = 0, speed = 110, color = {0.28, 0.72, 0.96}, mode = "patrol", target_peer = nil, buddy = nil, bubble = "", b_timer = 0, sus = false, alibi = false, cd = 0 },
        beta  = { id = "beta",  name = "Beta",  x = 640,  y = 355, tx = 1040, ty = 200, angle = 0, speed = 106, color = {0.26, 0.84, 0.54}, mode = "patrol", target_peer = nil, buddy = nil, bubble = "", b_timer = 0, sus = false, alibi = false, cd = 0 },
        gamma = { id = "gamma", name = "Gamma", x = 1010, y = 230, tx = 1040, ty = 475, angle = 3, speed = 114, color = {0.70, 0.50, 0.98}, mode = "patrol", target_peer = nil, buddy = nil, bubble = "", b_timer = 0, sus = false, alibi = false, cd = 0 },
        delta = { id = "delta", name = "Delta", x = 310,  y = 480, tx = 640,  ty = 530, angle = 0, speed = 104, color = {0.96, 0.62, 0.24}, mode = "patrol", target_peer = nil, buddy = nil, bubble = "", b_timer = 0, sus = false, alibi = false, cd = 0 },
    }

    player = {
        x = 640, y = 550, speed = 265,
        sabotaging = false, faking = false, bubble = "", b_timer = 0, distract_cd = 0
    }
end

local function vision_radius()
    return (blackout_timer > 0) and 95 or 225
end

local function can_see_player(c)
    local d = dist(c.x, c.y, player.x, player.y)
    if d > vision_radius() then return false end
    local ang_to_p = math.atan2(player.y - c.y, player.x - c.x)
    local diff = math.atan2(math.sin(ang_to_p - c.angle), math.cos(ang_to_p - c.angle))
    return math.abs(diff) < 0.62
end

local function find_uninformed_peer(witness)
    local best, best_d = nil, 99999
    for id, other in pairs(crew) do
        if id ~= witness.id and not other.sus then
            local d = dist(witness.x, witness.y, other.x, other.y)
            if d < best_d then best_d, best = d, other end
        end
    end
    return best
end

local function find_nearest_buddy(me)
    local best, best_d = nil, 99999
    for id, other in pairs(crew) do
        if id ~= me.id then
            local d = dist(me.x, me.y, other.x, other.y)
            -- Prefer grouping with another suspicious crewmate, otherwise nearest peer
            local score = other.sus and (d * 0.55) or d
            if score < best_d then best_d, best = score, other end
        end
    end
    return best
end

function love.load()
    font_big   = love.graphics.newFont(22)
    font_med   = love.graphics.newFont(15)
    font_small = love.graphics.newFont(13)
    reset_game()
end

function love.keypressed(key)
    if key == "escape" then love.event.quit()
    elseif key == "r" then reset_game()
    elseif key == "q" and game_state == "PLAYING" and blackout_cd <= 0 then
        blackout_timer = 5.0
        blackout_cd = 12.0
        player.bubble = "LIGHTS OUT! (5s)"
        player.b_timer = 1.8
        status_text = "BLACKOUT! Crewmates' vision cones shrunk for 5 seconds — move fast!"
    elseif key == "f" and game_state == "PLAYING" then
        -- Fake Task in front of a crewmate to build an ALIBI belief in C++17!
        local near_term = false
        for _, t in ipairs(terminals) do
            if dist(player.x, player.y, t.x, t.y) <= 85 then near_term = true break end
        end
        if not near_term then
            player.bubble = "Stand near a Terminal to Fake Task!"
            player.b_timer = 1.5
            return
        end
        local witnessed_by = nil
        for id, c in pairs(crew) do
            if not c.sus and not c.alibi and can_see_player(c) then
                witnessed_by = c
                break
            end
        end
        player.bubble = "Faking task... (Beep boop)"
        player.b_timer = 1.8
        if witnessed_by then
            vesna.vesna_post_goal(witnessed_by.id, "see_alibi", "")
            status_text = witnessed_by.name .. " saw you working! They now have alibi(player) and will REJECT FIPA accusations!"
        else
            status_text = "No crewmate saw you fake that task — do [F] inside someone's vision cone!"
        end
    elseif key == "e" and game_state == "PLAYING" and player.distract_cd <= 0 then
        local best, best_d = nil, 120
        for _, c in pairs(crew) do
            if c.mode == "report" then
                local d = dist(player.x, player.y, c.x, c.y)
                if d < best_d then best_d, best = d, c end
            end
        end
        if best then
            player.distract_cd = 2.5
            player.bubble = "Fake Alibi! 'Just fixing wires!'"
            player.b_timer = 2.0
            best.mode = "patrol"
            best.target_peer = nil
            best.cd = 3.5
            vesna.vesna_post_goal(best.id, "distract_witness", "")
            status_text = "Nice save! You distracted " .. best.name .. " before they could spread FIPA-KQML gossip!"
        end
    end
end

function love.update(dt)
    if player.b_timer > 0 then player.b_timer = player.b_timer - dt end
    if player.distract_cd > 0 then player.distract_cd = player.distract_cd - dt end
    if blackout_timer > 0 then blackout_timer = math.max(0, blackout_timer - dt) end
    if blackout_cd > 0 then blackout_cd = math.max(0, blackout_cd - dt) end

    -- 1. Player movement & Terminal sabotage
    player.sabotaging = false
    if game_state == "PLAYING" then
        local vx, vy = 0, 0
        if love.keyboard.isDown("a", "left")  then vx = vx - 1 end
        if love.keyboard.isDown("d", "right") then vx = vx + 1 end
        if love.keyboard.isDown("w", "up")    then vy = vy - 1 end
        if love.keyboard.isDown("s", "down")  then vy = vy + 1 end

        local active_term = nil
        for _, t in ipairs(terminals) do
            if not t.done and dist(player.x, player.y, t.x, t.y) <= 72 then
                active_term = t
                break
            end
        end

        if love.keyboard.isDown("space") and active_term then
            player.sabotaging = true
            active_term.progress = math.min(1.0, active_term.progress + dt / 1.4)
            if active_term.progress >= 1.0 then
                active_term.done = true
                sabotaged_count = sabotaged_count + 1
                player.bubble = active_term.label .. " sabotaged!"
                player.b_timer = 2.0
                if sabotaged_count >= 3 then
                    game_state = "WON"
                    status_text = "VICTORY! All 3 terminals sabotaged before the BDI crew reached quorum!"
                else
                    status_text = string.format("Sabotaged %d/3! Watch out for grouped crewmates!", sabotaged_count)
                end
            end
        else
            if vx ~= 0 or vy ~= 0 then
                local len = math.sqrt(vx*vx + vy*vy)
                player.x = math.max(70, math.min(1210, player.x + (vx/len)*player.speed*dt))
                player.y = math.max(92, math.min(608,  player.y + (vy/len)*player.speed*dt))
            end
        end
    end

    -- 2. Step native C++17 BDI crewmates
    step_timer = step_timer - dt
    if step_timer <= 0 then
        last_usec = vesna.vesna_step_all(2)
        step_timer = 0.14
    end

    -- 3. Poll C++17 emitted actions
    while vesna.vesna_poll_action(buf_agent, buf_action, buf_arg, BUF_SIZE) == 1 do
        local id, act, arg = ffi.string(buf_agent), ffi.string(buf_action), ffi.string(buf_arg)
        local c = crew[id]
        if c then
            if act == "say" then
                c.bubble = arg
                c.b_timer = 3.4
            elseif act == "patrol_next" then
                c.mode = "patrol"
                c.target_peer = nil
                c.buddy = nil
                c.tx, c.ty = pick_random_waypoint(c.x, c.y)
            elseif act == "seek_peer_to_report" then
                local peer = find_uninformed_peer(c)
                if peer then
                    c.mode = "report"
                    c.target_peer = peer.id
                else
                    c.mode = "buddy"
                end
            elseif act == "buddy_up" then
                c.mode = "buddy"
                local b = find_nearest_buddy(c)
                c.buddy = b and b.id or nil
            elseif act == "mark_suspicious" then
                c.sus = true
            elseif act == "mark_alibi" then
                c.alibi = true
            elseif act == "trigger_meeting" then
                game_state = "LOST"
                status_text = "EJECTED! 3 BDI Crewmates reached suspicion consensus via FIPA-KQML! Press [R] to retry."
                for _, member in pairs(crew) do
                    member.tx, member.ty = 640 + math.random(-70, 70), 355 + math.random(-50, 50)
                end
            end
        end
    end

    -- 4. Update crewmates: vision checks, FIPA reporting, AND Buddy System!
    for id, c in pairs(crew) do
        if c.b_timer > 0 then c.b_timer = c.b_timer - dt end
        if c.cd > 0 then c.cd = c.cd - dt end
        c.sus   = (vesna.vesna_has_suspect(id) == 1)
        c.alibi = (vesna.vesna_has_alibi(id) == 1)

        if game_state == "PLAYING" then
            if player.sabotaging and c.mode ~= "report" and c.cd <= 0 and can_see_player(c) then
                c.cd = 4.0
                c.mode = "report"
                vesna.vesna_post_goal(id, "witness_sabotage", "terminal")
                status_text = "CAUGHT BY " .. c.name .. "! Press [E] near them to Fake Alibi before they warn the crew!"
            end

            if c.mode == "report" then
                local peer = c.target_peer and crew[c.target_peer] or find_uninformed_peer(c)
                if peer and not peer.sus then
                    c.target_peer = peer.id
                    c.tx, c.ty = peer.x, peer.y
                    if dist(c.x, c.y, peer.x, peer.y) < 58 then
                        vesna.vesna_post_goal(id, "report_to_peer", peer.id)
                        add_beam(id, peer.id, "FIPA tell(suspect)", {0.96, 0.34, 0.34})
                        c.mode = "buddy"
                        c.buddy = peer.id
                        c.target_peer = nil
                        if peer.alibi then
                            status_text = peer.name .. " REJECTED " .. c.name .. "'s FIPA accusation because of your Alibi!"
                        else
                            status_text = c.name .. " warned " .. peer.name .. " via FIPA-KQML — now they're sticking together!"
                        end
                    end
                else
                    c.mode = "buddy"
                    c.target_peer = nil
                end
            elseif c.mode == "buddy" and c.sus then
                -- BUDDY SYSTEM: suspicious crewmates stay close to a partner instead of walking solo!
                local partner = (c.buddy and crew[c.buddy]) or find_nearest_buddy(c)
                if partner then
                    c.buddy = partner.id
                    local d_p = dist(c.x, c.y, partner.x, partner.y)
                    if d_p > 68 then
                        -- Catch up to buddy (staying slightly offset so they don't overlap)
                        c.tx = partner.x - 36
                        c.ty = partner.y + 24
                    elseif dist(c.x, c.y, c.tx, c.ty) < 25 then
                        -- If both are buddies and close, lead buddy picks a shared patrol point
                        if c.id < partner.id then
                            c.tx, c.ty = pick_random_waypoint(c.x, c.y)
                        end
                    end
                end
            elseif dist(c.x, c.y, c.tx, c.ty) < 22 then
                c.tx, c.ty = pick_random_waypoint(c.x, c.y)
            end
        end

        local dx, dy = c.tx - c.x, c.ty - c.y
        local d = math.sqrt(dx*dx + dy*dy)
        if d > 2 then
            local spd = (c.mode == "report") and (c.speed * 1.32) or c.speed
            local step = math.min(d, spd * dt)
            c.x = c.x + (dx / d) * step
            c.y = c.y + (dy / d) * step
            c.angle = math.atan2(dy, dx)
        end
    end

    suspect_count = vesna.vesna_count_suspects()
    if game_state == "PLAYING" and suspect_count >= 3 then
        vesna.vesna_post_goal("alpha", "call_meeting", "")
    end

    for i = #fipa_beams, 1, -1 do
        fipa_beams[i].t = fipa_beams[i].t - dt
        if fipa_beams[i].t <= 0 then table.remove(fipa_beams, i) end
    end
end

function love.draw()
    if blackout_timer > 0 then
        love.graphics.clear(0.02, 0.03, 0.06)
    else
        love.graphics.clear(0.06, 0.08, 0.13)
    end

    -- Top HUD
    love.graphics.setColor(0.04, 0.06, 0.10)
    love.graphics.rectangle("fill", 0, 0, 1280, 56)
    love.graphics.setFont(font_big)
    love.graphics.setColor(0.95, 0.97, 1.0)
    love.graphics.print("Among BDI", 28, 14)
    love.graphics.setFont(font_small)
    love.graphics.setColor(0.45, 0.88, 0.65)
    love.graphics.print("VEsNA-ProC++ (C++17) in Lua  ·  Alibis · FIPA-KQML · Buddy System", 172, 20)

    love.graphics.setFont(font_med)
    love.graphics.setColor(0.95, 0.80, 0.35)
    love.graphics.print(string.format("Sabotaged: %d/3", sabotaged_count), 690, 18)
    love.graphics.setColor(suspect_count >= 2 and {0.96, 0.36, 0.36} or {0.82, 0.90, 1.0})
    love.graphics.print(string.format("Votes: %d/3", suspect_count), 835, 18)
    love.graphics.setColor(blackout_cd <= 0 and {0.45, 0.88, 0.65} or {0.55, 0.62, 0.72})
    love.graphics.print(blackout_cd <= 0 and "[Q] Blackout OK" or string.format("[Q] %.0fs", blackout_cd), 955, 18)
    love.graphics.setColor(0.70, 0.82, 0.96)
    love.graphics.printf(string.format("%d FPS · %.1f us", love.timer.getFPS(), last_usec), 1105, 18, 148, "right")

    -- Corridors & Rooms
    local dim = (blackout_timer > 0) and 0.45 or 1.0
    love.graphics.setColor(0.11 * dim, 0.14 * dim, 0.21 * dim)
    love.graphics.rectangle("fill", 190, 160, 880, 55, 8, 8)
    love.graphics.rectangle("fill", 190, 495, 880, 55, 8, 8)
    love.graphics.rectangle("fill", 190, 180, 60, 340, 8, 8)
    love.graphics.rectangle("fill", 610, 180, 60, 350, 8, 8)
    love.graphics.rectangle("fill", 1010, 180, 60, 340, 8, 8)

    for _, r in ipairs(rooms) do
        local rx, ry = r.x - r.w * 0.5, r.y - r.h * 0.5
        love.graphics.setColor(r.color[1] * dim, r.color[2] * dim, r.color[3] * dim, 0.11)
        love.graphics.rectangle("fill", rx, ry, r.w, r.h, 12, 12)
        love.graphics.setColor(r.color[1] * dim, r.color[2] * dim, r.color[3] * dim, 0.52)
        love.graphics.setLineWidth(2)
        love.graphics.rectangle("line", rx, ry, r.w, r.h, 12, 12)
        love.graphics.setLineWidth(1)
        love.graphics.setFont(font_small)
        love.graphics.setColor(r.color[1], r.color[2], r.color[3], 0.9)
        love.graphics.printf(r.name, rx, ry + 8, r.w, "center")
    end

    -- Terminals
    for _, t in ipairs(terminals) do
        local col = t.done and {0.94, 0.30, 0.30} or {0.30, 0.90, 0.60}
        love.graphics.setColor(col[1], col[2], col[3], 0.22)
        love.graphics.circle("fill", t.x, t.y, 26)
        love.graphics.setColor(col[1], col[2], col[3])
        love.graphics.rectangle("fill", t.x - 15, t.y - 12, 30, 24, 5, 5)
        love.graphics.setColor(1, 1, 1)
        love.graphics.rectangle("line", t.x - 15, t.y - 12, 30, 24, 5, 5)
        love.graphics.setFont(font_small)
        love.graphics.setColor(0.95, 0.97, 1.0)
        love.graphics.printf(t.done and "SABOTAGED" or t.label, t.x - 65, t.y + 18, 130, "center")

        if t.progress > 0 and not t.done then
            love.graphics.setColor(0.1, 0.14, 0.2)
            love.graphics.rectangle("fill", t.x - 32, t.y - 26, 64, 8, 3, 3)
            love.graphics.setColor(1.0, 0.36, 0.36)
            love.graphics.rectangle("fill", t.x - 32, t.y - 26, 64 * t.progress, 8, 3, 3)
        end
    end

    -- Vision Cones
    local vr = vision_radius()
    for _, c in pairs(crew) do
        if c.mode == "report" then
            love.graphics.setColor(0.96, 0.30, 0.30, 0.22)
        elseif c.sus then
            love.graphics.setColor(0.96, 0.72, 0.22, 0.18)
        elseif c.alibi then
            love.graphics.setColor(0.25, 0.92, 0.56, 0.14)
        else
            love.graphics.setColor(c.color[1], c.color[2], c.color[3], 0.13)
        end
        love.graphics.arc("fill", c.x, c.y, vr, c.angle - 0.62, c.angle + 0.62)
    end

    -- Buddy link dashed/soft line between grouped suspicious crewmates
    for _, c in pairs(crew) do
        if c.mode == "buddy" and c.sus and c.buddy and crew[c.buddy] then
            local p = crew[c.buddy]
            if dist(c.x, c.y, p.x, p.y) < 110 then
                love.graphics.setColor(0.96, 0.72, 0.22, 0.45)
                love.graphics.setLineWidth(2)
                love.graphics.line(c.x, c.y, p.x, p.y)
                love.graphics.setLineWidth(1)
            end
        end
    end

    -- FIPA-KQML beams
    for _, b in ipairs(fipa_beams) do
        local a, c = crew[b.from], crew[b.to]
        if a and c then
            local alpha = math.min(1, (b.t / b.max_t) * 1.4)
            love.graphics.setColor(b.color[1], b.color[2], b.color[3], alpha)
            love.graphics.setLineWidth(3.5)
            love.graphics.line(a.x, a.y, c.x, c.y)
            love.graphics.setLineWidth(1)
            local mx, my = (a.x + c.x) * 0.5, (a.y + c.y) * 0.5 - 14
            love.graphics.setFont(font_small)
            local bw = font_small:getWidth(b.text) + 18
            love.graphics.setColor(0.05, 0.08, 0.12, alpha * 0.94)
            love.graphics.rectangle("fill", mx - bw * 0.5, my - 2, bw, 20, 5, 5)
            love.graphics.setColor(b.color[1], b.color[2], b.color[3], alpha)
            love.graphics.printf(b.text, mx - bw * 0.5, my, bw, "center")
        end
    end

    -- Crewmates
    for _, c in pairs(crew) do
        love.graphics.setColor(c.color[1], c.color[2], c.color[3])
        love.graphics.circle("fill", c.x, c.y, 21)
        local ring = c.sus and {1, 0.35, 0.35} or (c.alibi and {0.25, 0.94, 0.56} or {1, 1, 1})
        love.graphics.setColor(ring)
        love.graphics.setLineWidth((c.sus or c.alibi) and 3 or 1.5)
        love.graphics.circle("line", c.x, c.y, 21)
        love.graphics.setLineWidth(1)

        local vx, vy = math.cos(c.angle) * 9, math.sin(c.angle) * 9
        love.graphics.setColor(0.80, 0.94, 1.0)
        love.graphics.circle("fill", c.x + vx, c.y + vy, 7)

        love.graphics.setFont(font_small)
        love.graphics.setColor(ring)
        local tag = c.name
        if c.mode == "report" then tag = c.name .. " [WITNESS!]"
        elseif c.sus then tag = c.name .. " [BUDDY·SUS]"
        elseif c.alibi then tag = c.name .. " [ALIBI]" end
        love.graphics.printf(tag, c.x - 75, c.y + 25, 150, "center")

        if c.b_timer > 0 and c.bubble ~= "" then
            love.graphics.setFont(font_small)
            local bw = math.max(140, font_small:getWidth(c.bubble) + 20)
            local bx = math.max(16, math.min(1264 - bw, c.x - bw * 0.5))
            local by = c.y - 54
            love.graphics.setColor(0.05, 0.08, 0.13, 0.94)
            love.graphics.rectangle("fill", bx, by, bw, 26, 6, 6)
            love.graphics.setColor(ring)
            love.graphics.rectangle("line", bx, by, bw, 26, 6, 6)
            love.graphics.setColor(1, 1, 1)
            love.graphics.printf(c.bubble, bx, by + 5, bw, "center")
        end
    end

    -- Player (Impostor)
    love.graphics.setColor(player.sabotaging and {1.0, 0.28, 0.28} or {1.0, 0.86, 0.28})
    love.graphics.circle("fill", player.x, player.y, 22)
    love.graphics.setColor(1, 1, 1)
    love.graphics.setLineWidth(2.5)
    love.graphics.circle("line", player.x, player.y, 22)
    love.graphics.setLineWidth(1)
    love.graphics.setFont(font_small)
    love.graphics.setColor(1.0, 0.92, 0.55)
    love.graphics.printf("IMPOSTOR (YOU)", player.x - 65, player.y + 26, 130, "center")

    if player.b_timer > 0 and player.bubble ~= "" then
        love.graphics.setFont(font_small)
        local bw = math.max(140, font_small:getWidth(player.bubble) + 20)
        local bx = math.max(16, math.min(1264 - bw, player.x - bw * 0.5))
        local by = player.y - 54
        love.graphics.setColor(0.18, 0.12, 0.05, 0.95)
        love.graphics.rectangle("fill", bx, by, bw, 26, 6, 6)
        love.graphics.setColor(1.0, 0.86, 0.28)
        love.graphics.rectangle("line", bx, by, bw, 26, 6, 6)
        love.graphics.setColor(1, 1, 1)
        love.graphics.printf(player.bubble, bx, by + 5, bw, "center")
    end

    -- Bottom Bar
    love.graphics.setColor(0.04, 0.06, 0.10)
    love.graphics.rectangle("fill", 0, 654, 1280, 66)
    love.graphics.setColor(0.18, 0.26, 0.38)
    love.graphics.line(0, 654, 1280, 654)

    love.graphics.setFont(font_med)
    if game_state == "WON" then love.graphics.setColor(0.28, 0.92, 0.56)
    elseif game_state == "LOST" then love.graphics.setColor(0.96, 0.36, 0.36)
    else love.graphics.setColor(0.92, 0.95, 1.0) end
    love.graphics.print(status_text, 28, 678)

    love.graphics.setFont(font_small)
    love.graphics.setColor(0.65, 0.75, 0.88)
    love.graphics.printf("[WASD] Move · [SPACE] Sabotage · [F] Alibi · [E] Distract · [Q] Blackout · [R] Reset", 685, 680, 568, "right")
end

function love.quit()
    vesna.vesna_shutdown()
end
