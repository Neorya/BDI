/* ==========================================================================
   VEsNA-ProC++ — Lightweight 60 FPS Offline Slide Engine
   Supports: Smooth Transitions, Step Fragments, True Zoom-In Morphing,
             Live BDI Agent Pipeline Footline, Overview Grid ('O'), Fullscreen ('F')
   ========================================================================== */
(function () {
  const stage = document.getElementById("stage");
  const slides = Array.from(document.querySelectorAll(".slide"));
  const footline = document.getElementById("footline");
  const slideCounter = document.getElementById("slide-counter");
  const bdiStages = Array.from(document.querySelectorAll(".bdi-stage"));
  const bdiEdges = Array.from(document.querySelectorAll(".bdi-edge"));
  const overview = document.getElementById("overview");
  const ovGrid = document.getElementById("ov-grid");

  let currentIndex = 0;
  let currentStep = 0;
  let isTransitioning = false;
  let notesWin = null;
  let startTime = Date.now();

  // Responsive 16:9 scaling for any projector or monitor
  function scaleStage() {
    const scale = Math.min(window.innerWidth / 1280, window.innerHeight / 720);
    stage.style.transform = `scale(${scale})`;
  }
  window.addEventListener("resize", scaleStage);
  scaleStage();

  // Compute max step on a slide (fragments + optional zoom-focus step)
  function getMaxStep(slide) {
    const steps = Array.from(slide.querySelectorAll("[data-step]"))
      .map((el) => parseInt(el.dataset.step, 10))
      .filter((n) => !isNaN(n));
    let maxS = steps.length ? Math.max(...steps) : 0;
    if (slide.dataset.zoomStep) {
      maxS = Math.max(maxS, parseInt(slide.dataset.zoomStep, 10));
    }
    return maxS;
  }

  function applyStepState(slide, step) {
    const els = slide.querySelectorAll("[data-step]");
    els.forEach((el) => {
      const s = parseInt(el.dataset.step, 10);
      el.classList.toggle("revealed", s <= step);
    });
    const zoomStep = slide.dataset.zoomStep ? parseInt(slide.dataset.zoomStep, 10) : -1;
    slide.classList.toggle("zoom-active", zoomStep > 0 && step >= zoomStep);
  }

  function updateFootline(slide, idx) {
    const isPlain = slide.classList.contains("title-slide");
    footline.classList.toggle("hidden", isPlain);
    slideCounter.textContent = `${idx + 1} / ${slides.length}`;

    const stageNum = parseInt(slide.dataset.stage || "0", 10);
    bdiStages.forEach((el, i) => {
      const s = i + 1;
      el.classList.toggle("done", stageNum > s);
      el.classList.toggle("active", stageNum === s);
    });
    bdiEdges.forEach((el, i) => {
      const s = i + 1;
      el.classList.toggle("done", stageNum > s);
    });
  }

  function goToSlide(targetIdx, direction = 1, jumpToEndStep = false) {
    if (targetIdx < 0 || targetIdx >= slides.length || targetIdx === currentIndex) return;
    if (isTransitioning) return;
    isTransitioning = true;

    const prev = slides[currentIndex];
    const next = slides[targetIdx];

    const prevStage = prev.dataset.stage || "0";
    const nextStage = next.dataset.stage || "0";
    const isZoom = direction > 0 && next.dataset.transition === "zoom";
    const isSectionChange = prevStage !== nextStage;

    // Prepare next slide step state
    const nextMax = getMaxStep(next);
    currentStep = jumpToEndStep ? nextMax : 0;
    applyStepState(next, currentStep);

    // Clean classes
    slides.forEach((s) =>
      s.classList.remove("enter-push-right", "leave-push-left", "enter-push-left", "leave-push-right", "enter-zoom", "leave-zoom")
    );

    // Apply transition classes
    if (isZoom) {
      next.classList.add("enter-zoom");
      void next.offsetWidth;
      prev.classList.remove("active");
      prev.classList.add("leave-zoom");
      next.classList.remove("enter-zoom");
      next.classList.add("active");
    } else if (isSectionChange) {
      next.classList.add(direction > 0 ? "enter-push-right" : "enter-push-left");
      void next.offsetWidth;
      prev.classList.remove("active");
      prev.classList.add(direction > 0 ? "leave-push-left" : "leave-push-right");
      next.classList.remove("enter-push-right", "enter-push-left");
      next.classList.add("active");
    } else {
      prev.classList.remove("active");
      next.classList.add("active");
    }

    currentIndex = targetIdx;
    updateFootline(next, currentIndex);
    window.location.hash = `#${currentIndex + 1}`;
    syncNotesWindow();

    setTimeout(() => {
      prev.classList.remove("leave-push-left", "leave-push-right", "leave-zoom", "zoom-active");
      isTransitioning = false;
    }, 460);
  }

  function nextAction() {
    const slide = slides[currentIndex];
    const maxStep = getMaxStep(slide);
    if (currentStep < maxStep) {
      currentStep++;
      applyStepState(slide, currentStep);
      syncNotesWindow();
    } else if (currentIndex < slides.length - 1) {
      goToSlide(currentIndex + 1, 1, false);
    }
  }

  function prevAction() {
    const slide = slides[currentIndex];
    if (currentStep > 0) {
      currentStep--;
      applyStepState(slide, currentStep);
      syncNotesWindow();
    } else if (currentIndex > 0) {
      goToSlide(currentIndex - 1, -1, true);
    }
  }

  // Synced Speaker Notes Window (Press 'S') — 100% offline, works on file://
  function openNotesWindow() {
    if (notesWin && !notesWin.closed) {
      notesWin.focus();
      syncNotesWindow();
      return;
    }
    notesWin = window.open("", "VesnaSpeakerNotes", "width=620,height=520,menubar=no,toolbar=no,location=no,status=no");
    if (!notesWin) return;
    notesWin.document.write(`<!DOCTYPE html><html><head><title>Speaker Notes — VEsNA-ProC++</title>
      <style>
        body { font-family: system-ui, sans-serif; background: #0F172A; color: #F8FAFC; margin: 0; padding: 20px; line-height: 1.5; }
        .top { display: flex; justify-content: space-between; align-items: center; border-bottom: 1px solid #334155; padding-bottom: 10px; margin-bottom: 16px; }
        .badge { background: #1E3A8A; color: #BFDBFE; font-weight: 700; padding: 4px 10px; border-radius: 4px; font-size: 13px; }
        .timer { font-family: monospace; font-size: 20px; font-weight: 700; color: #38BDF8; cursor: pointer; }
        h2 { font-size: 18px; color: #93C5FD; margin: 0 0 12px 0; }
        .box { background: #1E293B; border-left: 4px solid #38BDF8; padding: 14px 18px; border-radius: 4px; font-size: 16.5px; margin-bottom: 14px; }
        .box ul { margin: 6px 0 0 18px; padding: 0; }
        .box li { margin-bottom: 8px; }
        .bridge { background: #172554; border-left: 4px solid #34D399; padding: 12px 16px; border-radius: 4px; font-size: 15px; color: #A7F3D0; margin-bottom: 16px; }
        .next { font-size: 13px; color: #94A3B8; border-top: 1px solid #334155; padding-top: 10px; }
        .lbl { font-size: 11px; text-transform: uppercase; letter-spacing: 0.08em; color: #94A3B8; display: block; margin-bottom: 4px; font-weight: 700; }
      </style></head><body>
      <div class="top"><span class="badge" id="n-pos">Slide 1 / 41</span><span class="timer" id="n-timer" title="Click to reset timer">00:00</span></div>
      <h2 id="n-title"></h2>
      <div class="box"><span class="lbl">Say (Simple English)</span><div id="n-say"></div></div>
      <div class="bridge"><span class="lbl" style="color:#6EE7B7;">Transition to Next Slide</span><div id="n-bridge"></div></div>
      <div class="next"><strong>Next slide:</strong> <span id="n-next"></span></div>
      </body></html>`);
    notesWin.document.close();
    notesWin.document.getElementById("n-timer").onclick = () => { startTime = Date.now(); };
    setInterval(() => {
      if (!notesWin || notesWin.closed) return;
      const secs = Math.floor((Date.now() - startTime) / 1000);
      const m = String(Math.floor(secs / 60)).padStart(2, "0");
      const s = String(secs % 60).padStart(2, "0");
      const tEl = notesWin.document.getElementById("n-timer");
      if (tEl) tEl.textContent = `${m}:${s}`;
    }, 500);
    syncNotesWindow();
  }

  function syncNotesWindow() {
    if (!notesWin || notesWin.closed) return;
    const slide = slides[currentIndex];
    const maxStep = getMaxStep(slide);
    const titleEl = slide.querySelector(".slide-title") || slide.querySelector("h1");
    const nextSlide = slides[currentIndex + 1];
    const nextTitleEl = nextSlide ? (nextSlide.querySelector(".slide-title") || nextSlide.querySelector("h1")) : null;

    const posEl = notesWin.document.getElementById("n-pos");
    if (posEl) posEl.textContent = `Slide ${currentIndex + 1} / ${slides.length}` + (maxStep > 0 ? `  (Click ${currentStep}/${maxStep})` : "");
    const tEl = notesWin.document.getElementById("n-title");
    if (tEl) tEl.textContent = titleEl ? titleEl.textContent.trim() : `Slide ${currentIndex + 1}`;
    const sayEl = notesWin.document.getElementById("n-say");
    if (sayEl) {
      const raw = slide.dataset.say || "Explain the main point shown on screen.";
      const parts = raw.split("|").map((s) => s.trim()).filter(Boolean);
      sayEl.innerHTML = parts.length > 1
        ? "<ul>" + parts.map((p) => `<li>${p}</li>`).join("") + "</ul>"
        : raw;
    }
    const brEl = notesWin.document.getElementById("n-bridge");
    if (brEl) brEl.textContent = slide.dataset.bridge || "Move smoothly to the next slide.";
    const nxtEl = notesWin.document.getElementById("n-next");
    if (nxtEl) nxtEl.textContent = nextTitleEl ? nextTitleEl.textContent.trim() : "End of presentation";
  }

  // Overview Grid ('O')
  function buildOverview() {
    ovGrid.innerHTML = "";
    slides.forEach((s, idx) => {
      const titleEl = s.querySelector(".slide-title") || s.querySelector("h1");
      const title = titleEl ? titleEl.textContent.trim() : `Slide ${idx + 1}`;
      const sec = s.dataset.sec || "";
      const item = document.createElement("div");
      item.className = "ov-item" + (idx === currentIndex ? " current" : "");
      item.innerHTML = `<div class="ov-num">#${idx + 1} ${sec ? "· " + sec : ""}</div><div class="ov-title">${title}</div>`;
      item.onclick = () => {
        overview.classList.remove("open");
        goToSlide(idx, idx > currentIndex ? 1 : -1, false);
      };
      ovGrid.appendChild(item);
    });
  }

  function toggleOverview() {
    if (overview.classList.contains("open")) {
      overview.classList.remove("open");
    } else {
      buildOverview();
      overview.classList.add("open");
    }
  }

  function toggleFullscreen() {
    if (!document.fullscreenElement) {
      document.documentElement.requestFullscreen().catch(() => {});
    } else {
      document.exitFullscreen().catch(() => {});
    }
  }

  // Keyboard controls
  document.addEventListener("keydown", (e) => {
    if (e.key === "Escape" && overview.classList.contains("open")) {
      overview.classList.remove("open");
      return;
    }
    if (e.key === "o" || e.key === "O") { toggleOverview(); return; }
    if (e.key === "f" || e.key === "F") { toggleFullscreen(); return; }
    if (e.key === "s" || e.key === "S") { openNotesWindow(); return; }
    if (overview.classList.contains("open")) return;

    if (e.key === "ArrowRight" || e.key === " " || e.key === "PageDown" || e.key === "Enter") {
      e.preventDefault();
      nextAction();
    } else if (e.key === "ArrowLeft" || e.key === "PageUp" || e.key === "Backspace") {
      e.preventDefault();
      prevAction();
    } else if (e.key === "Home") {
      goToSlide(0, -1, false);
    } else if (e.key === "End") {
      goToSlide(slides.length - 1, 1, false);
    }
  });

  // Click to advance (ignore clicks on interactive controls/videos)
  stage.addEventListener("click", (e) => {
    if (e.target.closest("video, button, a")) return;
    if (e.clientX < window.innerWidth * 0.22) {
      prevAction();
    } else {
      nextAction();
    }
  });

  // Initialize from URL hash or Slide 1
  const hashNum = parseInt(window.location.hash.replace("#", ""), 10);
  const startIdx = !isNaN(hashNum) && hashNum >= 1 && hashNum <= slides.length ? hashNum - 1 : 0;
  currentIndex = startIdx;
  slides[currentIndex].classList.add("active");
  applyStepState(slides[currentIndex], 0);
  updateFootline(slides[currentIndex], currentIndex);
})();
