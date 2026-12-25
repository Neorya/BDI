-- =============================================================================
-- VEsNA-ProC++ × LÖVE2D — "BDI Café" (6 Autonomous C++17 BDI Agents via FFI)
-- 1 Chef + 2 Waiters + 3 Customers coordinating via FIPA-KQML at 60 FPS!
-- =============================================================================

local ffi = require("ffi")

ffi.cdef[[
    void   vesna_init(void);
    void   vesna_shutdown(void);
    double vesna_step_all(int cycles);
    void   vesna_complete_action(const char* agent_name);
    void   vesna_post_goal(const char* agent_name, const char* goal);
    int    vesna_poll_action(char* out_agent, char* out_action, char* out_arg, int buf_size);
]]

local lib_path = love.filesystem.getSource() .. "/libvesna_coffee.so"
local vesna = ffi.load(lib_path)

local buf_agent  = ffi.new("char[256]")
local buf_action = ffi.new("char[256]")
local buf_arg    = ffi.new("char[256]")

-- Layout constants (1280 x 720)
local FLOOR_W = 890
local WIN_W   = 1280
local WIN_H   = 720

local WAYPOINTS = {
    stove        = { x = 445, y = 112 },
    pass_counter = { x = 445, y = 212 },
    counter_1    = { x = 250, y = 315 },
    counter_2    = { x = 640, y = 315 },
    table_1      = { x = 180, y = 515 },
    table_2      = { x = 445, y = 515 },
    table_3      = { x = 710, y = 515 },
    entrance     = { x = 445, y = 665 },
}

local TABLES = {
    table_1 = { x = 180, y = 565, label = "Table 1", guest = "Alice", item = nil },
    table_2 = { x = 445, y = 565, label = "Table 2", guest = "Marco", item = nil },
    table_3 = { x = 710, y = 565, label = "Table 3", guest = "Clara", item = nil },
}

local agents = {}
local agent_order = { "chef", "waiter_1", "waiter_2", "alice", "marco", "clara" }
local logs = {}
local particles = {}
local pass_dishes = {}

local paused = false
local last_cpp_us = 0.0
local orders_served = 0
local sim_time = 0.0

local font_title, font_sub, font_body, font_small, font_mono

local function add_log(tag, msg, color)
    table.insert(logs, 1, {
        tag   = tag,
        msg   = msg,
        color = color or { 0.85, 0.90, 0.96 },
        t     = sim_time,
    })
    if #logs > 14 then
        table.remove(logs)
    end
end

local function spawn_steam(x, y)
    table.insert(particles, {
        x = x + (math.random() - 0.5) * 24,
        y = y - 10,
        vy = -22 - math.random() * 18,
        life = 1.0,
        r = 4 + math.random() * 4,
    })
end

local function reset_simulation()
    vesna.vesna_init()
    logs = {}
    particles = {}
    pass_dishes = {}
    orders_served = 0
    sim_time = 0
    paused = false

    for _, t in pairs(TABLES) do t.item = nil end

    agents = {
        chef = {
            id = "chef", label = "Chef Luigi", role = "chef",
            x = 445, y = 112, speed = 155,
            color = { 0.95, 0.96, 0.98 }, accent = { 0.85, 0.25, 0.22 },
            state = "idle", action = nil, target = nil, timer = 0, duration = 0,
            carrying = nil, speech = "", speech_timer = 0,
        },
        waiter_1 = {
            id = "waiter_1", label = "Waiter 1", role = "waiter",
            x = 250, y = 315, speed = 185,
            color = { 0.16, 0.34, 0.62 }, accent = { 0.95, 0.80, 0.25 },
            state = "idle", action = nil, target = nil, timer = 0, duration = 0,
            carrying = nil, speech = "", speech_timer = 0,
        },
        waiter_2 = {
            id = "waiter_2", label = "Waiter 2", role = "waiter",
            x = 640, y = 315, speed = 185,
            color = { 0.14, 0.48, 0.56 }, accent = { 0.95, 0.80, 0.25 },
            state = "idle", action = nil, target = nil, timer = 0, duration = 0,
            carrying = nil, speech = "", speech_timer = 0,
        },
        alice = {
            id = "alice", label = "Alice", role = "customer",
            x = 390, y = 665, speed = 140,
            color = { 0.86, 0.36, 0.52 }, accent = { 1, 0.86, 0.90 },
            state = "idle", action = nil, target = nil, timer = 0, duration = 0,
            carrying = nil, speech = "", speech_timer = 0, reorder_cd = 0,
        },
        marco = {
            id = "marco", label = "Marco", role = "customer",
            x = 445, y = 665, speed = 140,
            color = { 0.26, 0.68, 0.44 }, accent = { 0.86, 1, 0.92 },
            state = "idle", action = nil, target = nil, timer = 0, duration = 0,
            carrying = nil, speech = "", speech_timer = 0, reorder_cd = 0,
        },
        clara = {
            id = "clara", label = "Clara", role = "customer",
            x = 500, y = 665, speed = 140,
            color = { 0.88, 0.56, 0.20 }, accent = { 1, 0.94, 0.82 },
            state = "idle", action = nil, target = nil, timer = 0, duration = 0,
            carrying = nil, speech = "", speech_timer = 0, reorder_cd = 0,
        },
    }

    add_log("SYSTEM", "6 C++17 BDI agents initialized via LuaJIT FFI", { 0.55, 0.88, 0.65 })
end

function love.load()
    love.window.setTitle("VEsNA-ProC++ × LÖVE2D — BDI Café (6 Autonomous Agents)")
    love.window.setMode(WIN_W, WIN_H, { resizable = false, vsync = true })

    font_title = love.graphics.newFont(20)
    font_sub   = love.graphics.newFont(14)
    font_body  = love.graphics.newFont(13)
    font_small = love.graphics.newFont(11)
    font_mono  = love.graphics.newFont(11)

    reset_simulation()
end

function love.quit()
    vesna.vesna_shutdown()
end

function love.keypressed(key)
    if key == "escape" then
        love.event.quit()
    elseif key == "r" then
        reset_simulation()
    elseif key == "space" then
        paused = not paused
    elseif key == "1" then
        vesna.vesna_post_goal("alice", "order_again")
        add_log("EVENT", "Alice wants another espresso!", { 0.96, 0.68, 0.76 })
    elseif key == "2" then
        vesna.vesna_post_goal("marco", "order_again")
        add_log("EVENT", "Marco wants another cappuccino!", { 0.62, 0.92, 0.72 })
    elseif key == "3" then
        vesna.vesna_post_goal("clara", "order_again")
        add_log("EVENT", "Clara wants another croissant!", { 0.98, 0.80, 0.52 })
    end
end

local function start_action(a, action, arg)
    if action == "move_to" then
        local wp = WAYPOINTS[arg]
        if wp then
            local ox, oy = 0, 0
            if a.role == "waiter" and arg:sub(1, 5) == "table" then
                oy = -34
            elseif a.role == "waiter" and arg == "pass_counter" then
                oy = 26
                ox = (a.id == "waiter_1") and -36 or 36
            elseif a.role == "chef" and arg == "pass_counter" then
                oy = -20
            end
            a.action = "move_to"
            a.target = { x = wp.x + ox, y = wp.y + oy, name = arg }
            a.state  = "Walking to " .. arg:gsub("_", " ")
        else
            vesna.vesna_complete_action(a.id)
        end
    elseif action == "cook_dish" then
        a.action   = "cook_dish"
        a.timer    = 0
        a.duration = 2.0
        a.carrying = arg
        a.state    = "Cooking " .. arg
        add_log("KITCHEN", "Chef started cooking " .. arg, { 1.0, 0.72, 0.45 })
    elseif action == "pickup" then
        a.action   = "pickup"
        a.timer    = 0
        a.duration = 0.45
        a.carrying = arg
        a.state    = "Picking up " .. arg
        if #pass_dishes > 0 then table.remove(pass_dishes, 1) end
    elseif action == "serve_table" then
        a.action   = "serve_table"
        a.timer    = 0
        a.duration = 0.5
        a.state    = "Serving " .. arg:gsub("_", " ")
        if TABLES[arg] then
            TABLES[arg].item = a.carrying or "coffee"
        end
        a.carrying = nil
        orders_served = orders_served + 1
        add_log("SERVED", a.label .. " served " .. arg:gsub("_", " "), { 0.50, 0.92, 0.65 })
    elseif action == "eat" then
        a.action   = "eat"
        a.timer    = 0
        a.duration = 3.2
        a.state    = "Enjoying " .. arg
    else
        vesna.vesna_complete_action(a.id)
    end
end

local function handle_emitted_action(agent_id, action, arg)
    local a = agents[agent_id]
    if not a then return end

    if action == "say" then
        a.speech = arg
        a.speech_timer = 3.2
        add_log(a.label, '"' .. arg .. '"', { 0.86, 0.91, 0.98 })
        return
    end

    a.queue = a.queue or {}
    if a.action then
        table.insert(a.queue, { action = action, arg = arg })
    else
        start_action(a, action, arg)
    end
end

function love.update(dt)
    if paused then return end
    sim_time = sim_time + dt

    -- 1. Step all 6 C++17 BDI agents inside VEsNA-ProC++
    last_cpp_us = vesna.vesna_step_all(2)

    -- 2. Drain emitted BDI actions from C++ queue
    while vesna.vesna_poll_action(buf_agent, buf_action, buf_arg, 256) == 1 do
        local ag  = ffi.string(buf_agent)
        local act = ffi.string(buf_action)
        local arg = ffi.string(buf_arg)
        handle_emitted_action(ag, act, arg)
    end

    -- 3. Animate physical actions and notify C++ when done (like BDIActionHandle!)
    for _, id in ipairs(agent_order) do
        local a = agents[id]
        if a.speech_timer > 0 then
            a.speech_timer = math.max(0, a.speech_timer - dt)
            if a.speech_timer == 0 then a.speech = "" end
        end

        if a.action == "move_to" and a.target then
            local dx = a.target.x - a.x
            local dy = a.target.y - a.y
            local dist = math.sqrt(dx * dx + dy * dy)
            local step = a.speed * dt
            if dist <= step then
                a.x = a.target.x
                a.y = a.target.y
                if a.role == "chef" and a.target.name == "pass_counter" and a.carrying then
                    table.insert(pass_dishes, a.carrying)
                    a.carrying = nil
                end
                a.action = nil
                a.target = nil
                a.state  = "idle"
                vesna.vesna_complete_action(id)
                if a.queue and #a.queue > 0 then
                    local nxt = table.remove(a.queue, 1)
                    start_action(a, nxt.action, nxt.arg)
                end
            else
                a.x = a.x + (dx / dist) * step
                a.y = a.y + (dy / dist) * step
            end
        elseif a.action == "cook_dish" or a.action == "pickup" or a.action == "serve_table" or a.action == "eat" then
            a.timer = a.timer + dt
            if a.action == "cook_dish" and math.random() < dt * 8 then
                spawn_steam(a.x, a.y - 16)
            end
            if a.timer >= a.duration then
                local finished = a.action
                a.action = nil
                a.state  = "idle"
                if finished == "eat" then
                    -- Clear plate on their table and schedule a cozy auto-reorder
                    for _, t in pairs(TABLES) do
                        if t.guest:lower() == id then t.item = nil end
                    end
                    a.reorder_cd = 5.0 + math.random() * 3.5
                end
                vesna.vesna_complete_action(id)
                if a.queue and #a.queue > 0 then
                    local nxt = table.remove(a.queue, 1)
                    start_action(a, nxt.action, nxt.arg)
                end
            end
        elseif a.role == "customer" and a.reorder_cd and a.reorder_cd > 0 then
            a.reorder_cd = a.reorder_cd - dt
            if a.reorder_cd <= 0 then
                a.reorder_cd = 0
                vesna.vesna_post_goal(id, "order_again")
            end
        end
    end

    -- 4. Update steam particles
    for i = #particles, 1, -1 do
        local p = particles[i]
        p.y = p.y + p.vy * dt
        p.life = p.life - dt * 0.9
        if p.life <= 0 then table.remove(particles, i) end
    end
end

local function draw_dish_icon(item, x, y)
    if item == "croissant" then
        love.graphics.setColor(0.90, 0.66, 0.28)
        love.graphics.ellipse("fill", x, y, 10, 6)
        love.graphics.setColor(0.55, 0.35, 0.12)
        love.graphics.ellipse("line", x, y, 10, 6)
    else
        -- Espresso / Cappuccino cup
        love.graphics.setColor(0.96, 0.96, 0.98)
        love.graphics.circle("fill", x, y, 7)
        love.graphics.setColor(item == "espresso" and { 0.28, 0.14, 0.08 } or { 0.68, 0.48, 0.32 })
        love.graphics.circle("fill", x, y, 4.5)
    end
end

local function draw_cafe_floor()
    -- Warm wooden dining floor
    love.graphics.setColor(0.95, 0.91, 0.84)
    love.graphics.rectangle("fill", 0, 0, FLOOR_W, WIN_H)

    -- Subtle floor planks
    love.graphics.setColor(0.90, 0.85, 0.77)
    for y = 230, WIN_H, 36 do
        love.graphics.line(0, y, FLOOR_W, y)
    end

    -- Kitchen Zone (top)
    love.graphics.setColor(0.88, 0.91, 0.94)
    love.graphics.rectangle("fill", 0, 0, FLOOR_W, 200)
    love.graphics.setColor(0.82, 0.86, 0.90)
    for x = 0, FLOOR_W, 40 do
        for y = 0, 199, 40 do
            if ((x / 40) + (y / 40)) % 2 == 0 then
                love.graphics.rectangle("fill", x, y, 40, 40)
            end
        end
    end

    -- Kitchen label
    love.graphics.setFont(font_sub)
    love.graphics.setColor(0.20, 0.30, 0.44)
    love.graphics.print("KITCHEN (Chef Agent)", 24, 18)

    -- Stove
    love.graphics.setColor(0.24, 0.28, 0.34)
    love.graphics.rectangle("fill", 375, 42, 140, 48, 8, 8)
    love.graphics.setColor(0.88, 0.34, 0.22)
    love.graphics.circle("fill", 412, 66, 13)
    love.graphics.circle("fill", 478, 66, 13)
    love.graphics.setColor(1, 0.72, 0.35)
    love.graphics.circle("fill", 412, 66, 6)
    love.graphics.circle("fill", 478, 66, 6)

    -- Pass Counter separating kitchen & dining room
    love.graphics.setColor(0.45, 0.30, 0.18)
    love.graphics.rectangle("fill", 70, 194, FLOOR_W - 140, 26, 6, 6)
    love.graphics.setColor(0.98, 0.95, 0.88)
    love.graphics.setFont(font_small)
    love.graphics.printf("SERVICE PASS COUNTER", 70, 200, FLOOR_W - 140, "center")

    -- Dishes waiting on pass counter
    for i, item in ipairs(pass_dishes) do
        draw_dish_icon(item, 415 + (i - 1) * 28, 207)
    end

    -- Waiter home markers
    love.graphics.setColor(0.75, 0.70, 0.62, 0.5)
    love.graphics.circle("line", WAYPOINTS.counter_1.x, WAYPOINTS.counter_1.y, 24)
    love.graphics.circle("line", WAYPOINTS.counter_2.x, WAYPOINTS.counter_2.y, 24)

    -- Dining Tables
    for _, t in pairs(TABLES) do
        -- Shadow
        love.graphics.setColor(0, 0, 0, 0.10)
        love.graphics.circle("fill", t.x + 4, t.y + 6, 44)
        -- Table top
        love.graphics.setColor(0.56, 0.37, 0.22)
        love.graphics.circle("fill", t.x, t.y, 44)
        love.graphics.setColor(0.40, 0.25, 0.14)
        love.graphics.setLineWidth(2.5)
        love.graphics.circle("line", t.x, t.y, 44)
        love.graphics.setLineWidth(1)

        -- Table label
        love.graphics.setFont(font_small)
        love.graphics.setColor(0.98, 0.94, 0.86)
        love.graphics.printf(t.label, t.x - 40, t.y + 18, 80, "center")

        if t.item then
            draw_dish_icon(t.item, t.x, t.y - 4)
        end
    end

    -- Steam particles
    for _, p in ipairs(particles) do
        love.graphics.setColor(1, 1, 1, p.life * 0.75)
        love.graphics.circle("fill", p.x, p.y, p.r)
    end
end

local function draw_agent(a)
    -- Shadow
    love.graphics.setColor(0, 0, 0, 0.16)
    love.graphics.ellipse("fill", a.x, a.y + 16, 17, 7)

    -- Body
    love.graphics.setColor(a.color)
    love.graphics.circle("fill", a.x, a.y, 18)
    love.graphics.setColor(0.12, 0.16, 0.24)
    love.graphics.setLineWidth(2)
    love.graphics.circle("line", a.x, a.y, 18)
    love.graphics.setLineWidth(1)

    -- Role badge
    if a.role == "chef" then
        -- White chef toque
        love.graphics.setColor(1, 1, 1)
        love.graphics.circle("fill", a.x - 7, a.y - 20, 7)
        love.graphics.circle("fill", a.x + 7, a.y - 20, 7)
        love.graphics.circle("fill", a.x, a.y - 23, 8)
        love.graphics.setColor(0.2, 0.2, 0.25)
        love.graphics.rectangle("line", a.x - 10, a.y - 17, 20, 5)
    elseif a.role == "waiter" then
        -- Bow tie
        love.graphics.setColor(a.accent)
        love.graphics.polygon("fill", a.x - 7, a.y + 4, a.x, a.y + 7, a.x - 7, a.y + 10)
        love.graphics.polygon("fill", a.x + 7, a.y + 4, a.x, a.y + 7, a.x + 7, a.y + 10)
    end

    -- Carried dish
    if a.carrying then
        draw_dish_icon(a.carrying, a.x + 20, a.y - 4)
    end

    -- Progress arc when cooking / eating
    if (a.action == "cook_dish" or a.action == "eat") and a.duration > 0 then
        local frac = math.min(1, a.timer / a.duration)
        love.graphics.setColor(0.15, 0.72, 0.42)
        love.graphics.setLineWidth(3.5)
        love.graphics.arc("line", "open", a.x, a.y, 24, -math.pi / 2, -math.pi / 2 + frac * math.pi * 2)
        love.graphics.setLineWidth(1)
    end

    -- Nameplate
    love.graphics.setFont(font_small)
    love.graphics.setColor(0.10, 0.14, 0.22)
    love.graphics.printf(a.label, a.x - 45, a.y + 22, 90, "center")

    -- Speech bubble
    if a.speech and a.speech ~= "" then
        local w = math.min(210, font_small:getWidth(a.speech) + 18)
        local bx = math.max(8, math.min(FLOOR_W - w - 8, a.x - w / 2))
        local by = a.y - 52
        love.graphics.setColor(1, 1, 1, 0.96)
        love.graphics.rectangle("fill", bx, by, w, 24, 8, 8)
        love.graphics.setColor(0.12, 0.22, 0.36)
        love.graphics.rectangle("line", bx, by, w, 24, 8, 8)
        love.graphics.setColor(0.08, 0.12, 0.18)
        love.graphics.printf(a.speech, bx + 4, by + 5, w - 8, "center")
    end
end

local function draw_sidebar()
    local sx = FLOOR_W
    local sw = WIN_W - FLOOR_W

    love.graphics.setColor(0.08, 0.13, 0.21)
    love.graphics.rectangle("fill", sx, 0, sw, WIN_H)

    -- Title
    love.graphics.setFont(font_title)
    love.graphics.setColor(1, 1, 1)
    love.graphics.print("VEsNA-ProC++ · BDI Café", sx + 20, 18)

    love.graphics.setFont(font_small)
    love.graphics.setColor(0.60, 0.76, 0.92)
    love.graphics.print("6 C++17 BDI Agents · LÖVE2D + LuaJIT FFI", sx + 20, 44)

    -- Metrics bar
    love.graphics.setColor(0.13, 0.20, 0.30)
    love.graphics.rectangle("fill", sx + 20, 68, sw - 40, 48, 8, 8)
    love.graphics.setFont(font_body)
    love.graphics.setColor(0.45, 0.92, 0.62)
    love.graphics.print(string.format("FPS: %d", love.timer.getFPS()), sx + 32, 76)
    love.graphics.setColor(0.98, 0.80, 0.42)
    love.graphics.print(string.format("C++ Step: %.1f µs", last_cpp_us), sx + 125, 76)
    love.graphics.setColor(0.75, 0.86, 0.98)
    love.graphics.print(string.format("Served: %d", orders_served), sx + 275, 76)

    -- Agent statuses
    love.graphics.setFont(font_sub)
    love.graphics.setColor(0.85, 0.90, 0.98)
    love.graphics.print("Live BDI Agents", sx + 20, 132)

    local y = 156
    love.graphics.setFont(font_small)
    for _, id in ipairs(agent_order) do
        local a = agents[id]
        love.graphics.setColor(0.12, 0.18, 0.28)
        love.graphics.rectangle("fill", sx + 20, y, sw - 40, 28, 6, 6)
        love.graphics.setColor(a.color)
        love.graphics.circle("fill", sx + 34, y + 14, 6)
        love.graphics.setColor(1, 1, 1)
        love.graphics.print(a.label, sx + 48, y + 7)
        love.graphics.setColor(0.68, 0.78, 0.88)
        love.graphics.printf(a.state, sx + 135, y + 7, sw - 165, "right")
        y = y + 34
    end

    -- Live FIPA-KQML / Activity Feed
    love.graphics.setFont(font_sub)
    love.graphics.setColor(0.85, 0.90, 0.98)
    love.graphics.print("FIPA-KQML & BDI Log", sx + 20, y + 10)

    local ly = y + 34
    love.graphics.setFont(font_mono)
    for _, entry in ipairs(logs) do
        if ly > WIN_H - 76 then break end
        love.graphics.setColor(entry.color)
        love.graphics.printf(string.format("[%s] %s", entry.tag, entry.msg), sx + 20, ly, sw - 40, "left")
        ly = ly + 22
    end

    -- Controls footer
    love.graphics.setColor(0.13, 0.20, 0.30)
    love.graphics.rectangle("fill", sx + 20, WIN_H - 54, sw - 40, 38, 8, 8)
    love.graphics.setFont(font_small)
    love.graphics.setColor(0.82, 0.88, 0.95)
    love.graphics.printf("[1/2/3] Reorder   [SPACE] Pause   [R] Reset", sx + 20, WIN_H - 42, sw - 40, "center")
end

function love.draw()
    draw_cafe_floor()
    for _, id in ipairs(agent_order) do
        draw_agent(agents[id])
    end
    draw_sidebar()

    if paused then
        love.graphics.setColor(0, 0, 0, 0.45)
        love.graphics.rectangle("fill", 0, 0, FLOOR_W, WIN_H)
        love.graphics.setFont(font_title)
        love.graphics.setColor(1, 1, 1)
        love.graphics.printf("PAUSED (Press SPACE)", 0, WIN_H / 2 - 14, FLOOR_W, "center")
    end
end
