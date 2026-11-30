/**
 * WarGames M2 · Shared Mobile & Touch Runtime (v2g-mobile.js)
 *
 * Loaded by all 18 HTML5 Canvas builds via:
 *   <script src="../../../../v2g-mobile.js" data-profile="..."></script>
 *
 * Design goals:
 * - Zero visual footprint on desktop (fine pointer / wide screen) unless ?touch=1.
 * - Universal mobile hygiene: 100dvh, touch-action: none, overscroll-behavior: none,
 *   no double-tap zoom, no callout/selection, WebAudio unlock on first touch.
 * - Multi-touch-safe virtual controls tailored per game profile, dispatching real
 *   KeyboardEvent keydown/keyup events that match each game's exact bindings.
 */
(function () {
  'use strict';

  const scriptEl = document.currentScript;
  const PROFILE = (scriptEl && scriptEl.getAttribute('data-profile')) || 'touch-only';
  const params = new URLSearchParams(location.search);
  const FORCE_TOUCH = params.get('touch') === '1' || params.get('mobile') === '1';

  const isTouchDevice = () =>
    FORCE_TOUCH ||
    (window.matchMedia && window.matchMedia('(pointer: coarse)').matches) ||
    ('ontouchstart' in window && navigator.maxTouchPoints > 0);

  // 1. Universal mobile CSS hygiene (always active; harmless on desktop, critical on mobile)
  const style = document.createElement('style');
  style.id = 'v2g-mobile-style';
  style.textContent = `
    html, body {
      height: 100%;
      height: 100dvh;
      width: 100%;
      margin: 0;
      padding: 0;
      overflow: hidden;
      overscroll-behavior: none;
      touch-action: none;
      -webkit-user-select: none;
      user-select: none;
      -webkit-touch-callout: none;
      -webkit-tap-highlight-color: transparent;
    }
    canvas {
      touch-action: none !important;
      max-width: 100vw !important;
      max-height: 100dvh !important;
      -webkit-tap-highlight-color: transparent;
    }

    /* Virtual Touch Controls Overlay (only visible on touch devices / ?touch=1) */
    #v2g-pad {
      position: fixed;
      inset: 0;
      z-index: 9999;
      pointer-events: none;
      display: none;
      font-family: ui-monospace, SFMono-Regular, Menlo, Monaco, Consolas, monospace;
      padding:
        max(6px, env(safe-area-inset-top))
        max(8px, env(safe-area-inset-right))
        max(8px, env(safe-area-inset-bottom))
        max(8px, env(safe-area-inset-left));
      box-sizing: border-box;
    }
    #v2g-pad.v2g-on {
      display: block;
    }
    #v2g-pad.v2g-hidden .v2g-cluster {
      opacity: 0;
      pointer-events: none !important;
      transform: translateY(10px);
    }

    .v2g-cluster {
      position: absolute;
      bottom: max(10px, env(safe-area-inset-bottom));
      display: flex;
      align-items: flex-end;
      gap: 8px;
      pointer-events: none;
      transition: opacity 0.18s ease, transform 0.18s ease;
    }
    .v2g-left {
      left: max(10px, env(safe-area-inset-left));
    }
    .v2g-right {
      right: max(10px, env(safe-area-inset-right));
    }
    .v2g-top-right {
      position: absolute;
      top: max(6px, env(safe-area-inset-top));
      right: max(8px, env(safe-area-inset-right));
      display: flex;
      gap: 6px;
      pointer-events: auto;
    }

    .v2g-btn {
      pointer-events: auto;
      touch-action: none;
      appearance: none;
      border: 1.5px solid rgba(255, 255, 255, 0.28);
      background: rgba(10, 10, 12, 0.56);
      color: rgba(245, 242, 232, 0.92);
      backdrop-filter: blur(6px);
      -webkit-backdrop-filter: blur(6px);
      border-radius: 12px;
      min-width: 50px;
      min-height: 50px;
      padding: 0 12px;
      font: 700 12px/1 ui-monospace, SFMono-Regular, Menlo, monospace;
      letter-spacing: 0.04em;
      text-transform: uppercase;
      display: inline-flex;
      align-items: center;
      justify-content: center;
      box-shadow: 0 4px 14px rgba(0, 0, 0, 0.45);
      transition: transform 0.06s ease, background 0.06s ease, border-color 0.06s ease;
      cursor: pointer;
    }
    .v2g-btn.v2g-pressed {
      transform: scale(0.92);
      background: rgba(224, 163, 90, 0.42);
      border-color: rgba(224, 163, 90, 0.95);
      color: #fff;
    }
    .v2g-btn.v2g-primary {
      min-width: 60px;
      min-height: 60px;
      border-radius: 50%;
      border-color: rgba(224, 163, 90, 0.65);
      background: rgba(224, 163, 90, 0.22);
      color: #ffdfa8;
      font-size: 11px;
    }
    .v2g-btn.v2g-primary.v2g-pressed {
      background: rgba(224, 163, 90, 0.65);
      color: #0b0b0a;
    }
    .v2g-btn.v2g-secondary {
      min-width: 52px;
      min-height: 52px;
      border-radius: 50%;
      border-color: rgba(74, 246, 195, 0.55);
      background: rgba(74, 246, 195, 0.16);
      color: #b7ffea;
      font-size: 10.5px;
    }
    .v2g-btn.v2g-secondary.v2g-pressed {
      background: rgba(74, 246, 195, 0.55);
      color: #06100d;
    }
    .v2g-btn.v2g-mini {
      min-width: 34px;
      min-height: 30px;
      padding: 0 8px;
      border-radius: 7px;
      font-size: 10px;
      opacity: 0.72;
      background: rgba(8, 8, 10, 0.52);
    }
    .v2g-btn.v2g-mini:active, .v2g-btn.v2g-mini.v2g-pressed {
      opacity: 1;
    }

    /* Compact 4-way D-pad grid */
    .v2g-dpad {
      display: grid;
      grid-template-columns: repeat(3, 44px);
      grid-template-rows: repeat(3, 44px);
      gap: 4px;
      pointer-events: none;
    }
    .v2g-dpad .v2g-btn {
      min-width: 44px;
      min-height: 44px;
      padding: 0;
      border-radius: 10px;
      font-size: 16px;
    }
    .v2g-lr {
      display: flex;
      gap: 8px;
      align-items: center;
      pointer-events: none;
    }
    .v2g-lr .v2g-btn {
      min-width: 56px;
      min-height: 54px;
      font-size: 18px;
    }

    /* Scale down slightly in very small iframes (portrait mobile 16:9 embed) */
    @media (max-height: 290px) {
      .v2g-cluster { bottom: 5px; gap: 5px; }
      .v2g-left { left: 6px; }
      .v2g-right { right: 6px; }
      .v2g-btn { min-width: 38px; min-height: 38px; padding: 0 8px; font-size: 10px; border-radius: 9px; }
      .v2g-btn.v2g-primary { min-width: 46px; min-height: 46px; font-size: 9.5px; }
      .v2g-btn.v2g-secondary { min-width: 40px; min-height: 40px; font-size: 9px; }
      .v2g-lr .v2g-btn { min-width: 44px; min-height: 42px; font-size: 14px; }
      .v2g-dpad { grid-template-columns: repeat(3, 34px); grid-template-rows: repeat(3, 34px); gap: 3px; }
      .v2g-dpad .v2g-btn { min-width: 34px; min-height: 34px; font-size: 13px; border-radius: 8px; }
      .v2g-btn.v2g-mini { min-width: 28px; min-height: 24px; padding: 0 6px; font-size: 9px; }
    }
  `;
  (document.head || document.documentElement).appendChild(style);

  // Prevent iOS Safari pinch-to-zoom gestures inside the game frame
  document.addEventListener('gesturestart', function (e) { e.preventDefault(); }, { passive: false });
  document.addEventListener('gesturechange', function (e) { e.preventDefault(); }, { passive: false });

  // Synthetic keyboard dispatcher matching standard DOM KeyboardEvent fields
  const KEY_MAP = {
    ArrowLeft: { key: 'ArrowLeft', keyCode: 37 },
    ArrowUp: { key: 'ArrowUp', keyCode: 38 },
    ArrowRight: { key: 'ArrowRight', keyCode: 39 },
    ArrowDown: { key: 'ArrowDown', keyCode: 40 },
    Space: { key: ' ', keyCode: 32 },
    Enter: { key: 'Enter', keyCode: 13 },
    Escape: { key: 'Escape', keyCode: 27 },
    ShiftLeft: { key: 'Shift', keyCode: 16 },
    KeyE: { key: 'e', keyCode: 69 },
    KeyB: { key: 'b', keyCode: 66 },
    KeyN: { key: 'n', keyCode: 78 },
    KeyT: { key: 't', keyCode: 84 },
    KeyR: { key: 'r', keyCode: 82 },
    KeyP: { key: 'p', keyCode: 80 },
    KeyA: { key: 'a', keyCode: 65 },
    KeyD: { key: 'd', keyCode: 68 },
    KeyW: { key: 'w', keyCode: 87 },
    KeyS: { key: 's', keyCode: 83 },
  };

  const activeKeys = new Map(); // code -> count of pointers holding it

  function dispatchKey(type, code) {
    const info = KEY_MAP[code] || { key: code, keyCode: 0 };
    const ev = new KeyboardEvent(type, {
      code: code,
      key: info.key,
      bubbles: true,
      cancelable: true,
      repeat: false,
    });
    window.dispatchEvent(ev);
  }

  function pressKey(code) {
    const n = activeKeys.get(code) || 0;
    activeKeys.set(code, n + 1);
    if (n === 0) dispatchKey('keydown', code);
  }

  function releaseKey(code) {
    const n = activeKeys.get(code) || 0;
    if (n <= 1) {
      activeKeys.delete(code);
      if (n === 1) dispatchKey('keyup', code);
    } else {
      activeKeys.set(code, n - 1);
    }
  }

  function releaseAllKeys() {
    for (const code of Array.from(activeKeys.keys())) {
      activeKeys.delete(code);
      dispatchKey('keyup', code);
    }
  }
  window.addEventListener('blur', releaseAllKeys);
  document.addEventListener('visibilitychange', () => {
    if (document.hidden) releaseAllKeys();
  });

  // Allow parent playtest.html to trigger keys or toggle pad via postMessage
  window.addEventListener('message', (e) => {
    const d = e.data;
    if (!d || typeof d !== 'object') return;
    if (d.type === 'v2g-key-down' && d.code) pressKey(d.code);
    else if (d.type === 'v2g-key-up' && d.code) releaseKey(d.code);
    else if (d.type === 'v2g-key-tap' && d.code) {
      pressKey(d.code);
      setTimeout(() => releaseKey(d.code), 85);
    }
  });

  // Profile definitions
  const PROFILES = {
    'platform-dash': {
      left: 'lr',
      right: [
        { label: 'DASH', code: 'ShiftLeft', cls: 'v2g-secondary' },
        { label: 'JUMP', code: 'Space', cls: 'v2g-primary' },
      ],
      top: [{ label: '↻', code: 'KeyR', tap: true }],
    },
    'platform-probe': {
      left: 'lr',
      right: [
        { label: 'TEST', code: 'KeyE', cls: 'v2g-secondary' },
        { label: 'JUMP', code: 'Space', cls: 'v2g-primary' },
      ],
      top: [{ label: '↻', code: 'KeyR', tap: true }],
    },
    'shooter': {
      left: 'lr-jump',
      right: [
        { label: 'BEAM', code: 'ShiftLeft', cls: 'v2g-secondary' },
        { label: 'FIRE', code: 'Space', cls: 'v2g-primary' },
      ],
      top: [{ label: '↻', code: 'KeyR', tap: true }],
    },
    'stealth': {
      left: 'dpad',
      right: [
        { label: 'SNEAK', code: 'ShiftLeft', cls: 'v2g-secondary' },
        { label: 'USE', code: 'Space', cls: 'v2g-primary' },
      ],
      top: [{ label: '↻', code: 'KeyR', tap: true }],
    },
    'rpg-walk': {
      left: 'dpad',
      right: [
        { label: 'LOOK', code: 'KeyB', cls: 'v2g-secondary', tap: true },
      ],
      top: [{ label: '↻', code: 'KeyR', tap: true }],
      defaultCollapsed: true, // Canvas drag already steers; pad is 1-tap toggleable
    },
    'rpg-village': {
      left: 'dpad',
      right: [
        { label: 'NOTES', code: 'KeyN', cls: 'v2g-secondary', tap: true },
        { label: 'TALK', code: 'Space', cls: 'v2g-primary', tap: true },
      ],
      top: [{ label: '↻', code: 'KeyR', tap: true }],
      defaultCollapsed: true, // Tap-to-walk & tap-villager already work; pad is 1-tap toggleable
    },
    'absorb': {
      left: null,
      right: [
        { label: 'PULSE', code: 'Space', cls: 'v2g-primary' },
      ],
      top: [{ label: '↻', code: 'KeyR', tap: true }],
    },
    'sushi': {
      left: 'lr',
      right: [
        { label: 'CUT', code: 'Space', cls: 'v2g-primary', tap: true },
      ],
      top: [{ label: '↻', code: 'KeyR', tap: true }],
    },
    'tv': {
      left: null,
      right: [
        { label: 'CH −', code: 'ArrowLeft', cls: 'v2g-secondary', tap: true },
        { label: 'CH +', code: 'ArrowRight', cls: 'v2g-primary', tap: true },
      ],
      top: [],
    },
    'touch-only': null,
  };

  function bindTouchButton(btn, code, isTap) {
    const heldPointers = new Set();

    const down = (e) => {
      e.preventDefault();
      e.stopPropagation();
      if (btn.setPointerCapture) {
        try { btn.setPointerCapture(e.pointerId); } catch (_) {}
      }
      if (!heldPointers.has(e.pointerId)) {
        heldPointers.add(e.pointerId);
        btn.classList.add('v2g-pressed');
        pressKey(code);
        if (isTap) {
          setTimeout(() => {
            if (heldPointers.has(e.pointerId)) {
              heldPointers.delete(e.pointerId);
              btn.classList.remove('v2g-pressed');
              releaseKey(code);
            }
          }, 95);
        }
      }
    };

    const up = (e) => {
      e.preventDefault();
      e.stopPropagation();
      if (heldPointers.has(e.pointerId)) {
        heldPointers.delete(e.pointerId);
        if (heldPointers.size === 0) btn.classList.remove('v2g-pressed');
        releaseKey(code);
      }
    };

    btn.addEventListener('pointerdown', down, { passive: false });
    btn.addEventListener('pointerup', up, { passive: false });
    btn.addEventListener('pointercancel', up, { passive: false });
    btn.addEventListener('lostpointercapture', up, { passive: false });
  }

  function makeBtn(label, code, extraCls, isTap) {
    const b = document.createElement('button');
    b.type = 'button';
    b.className = 'v2g-btn' + (extraCls ? ' ' + extraCls : '');
    b.textContent = label;
    b.setAttribute('aria-label', label);
    bindTouchButton(b, code, isTap);
    return b;
  }

  function buildPad() {
    const cfg = PROFILES[PROFILE];
    if (!cfg) return;

    const pad = document.createElement('div');
    pad.id = 'v2g-pad';
    if (isTouchDevice()) pad.classList.add('v2g-on');
    if (cfg.defaultCollapsed) pad.classList.add('v2g-hidden');

    // Left cluster
    if (cfg.left) {
      const left = document.createElement('div');
      left.className = 'v2g-cluster v2g-left';
      if (cfg.left === 'lr') {
        const wrap = document.createElement('div');
        wrap.className = 'v2g-lr';
        wrap.appendChild(makeBtn('◀', 'ArrowLeft'));
        wrap.appendChild(makeBtn('▶', 'ArrowRight'));
        left.appendChild(wrap);
      } else if (cfg.left === 'lr-jump') {
        const wrap = document.createElement('div');
        wrap.className = 'v2g-lr';
        wrap.appendChild(makeBtn('◀', 'ArrowLeft'));
        wrap.appendChild(makeBtn('▲', 'ArrowUp'));
        wrap.appendChild(makeBtn('▶', 'ArrowRight'));
        left.appendChild(wrap);
      } else if (cfg.left === 'dpad') {
        const grid = document.createElement('div');
        grid.className = 'v2g-dpad';
        const cells = [
          null, { l: '▲', c: 'ArrowUp' }, null,
          { l: '◀', c: 'ArrowLeft' }, null, { l: '▶', c: 'ArrowRight' },
          null, { l: '▼', c: 'ArrowDown' }, null,
        ];
        cells.forEach((cell) => {
          if (!cell) {
            const sp = document.createElement('div');
            grid.appendChild(sp);
          } else {
            grid.appendChild(makeBtn(cell.l, cell.c));
          }
        });
        left.appendChild(grid);
      }
      pad.appendChild(left);
    }

    // Right cluster
    if (cfg.right && cfg.right.length) {
      const right = document.createElement('div');
      right.className = 'v2g-cluster v2g-right';
      cfg.right.forEach((item) => {
        right.appendChild(makeBtn(item.label, item.code, item.cls, item.tap));
      });
      pad.appendChild(right);
    }

    // Top-right mini utility buttons (Pad toggle + optional Reset)
    const topRight = document.createElement('div');
    topRight.className = 'v2g-top-right';
    if (cfg.top) {
      cfg.top.forEach((item) => {
        topRight.appendChild(makeBtn(item.label, item.code, 'v2g-mini', item.tap));
      });
    }
    const toggleBtn = document.createElement('button');
    toggleBtn.type = 'button';
    toggleBtn.className = 'v2g-btn v2g-mini';
    toggleBtn.textContent = cfg.defaultCollapsed ? 'PAD' : 'HIDE';
    toggleBtn.setAttribute('aria-label', 'Toggle Touch Controls');
    toggleBtn.addEventListener('pointerdown', (e) => {
      e.preventDefault();
      e.stopPropagation();
      const hidden = pad.classList.toggle('v2g-hidden');
      toggleBtn.textContent = hidden ? 'PAD' : 'HIDE';
    }, { passive: false });
    topRight.appendChild(toggleBtn);
    pad.appendChild(topRight);

    document.body.appendChild(pad);

    // If user starts touching a hybrid device (e.g. iPad / Surface), reveal pad
    window.addEventListener('touchstart', function revealOnce() {
      pad.classList.add('v2g-on');
      window.removeEventListener('touchstart', revealOnce);
    }, { passive: true });
  }

  if (document.readyState === 'loading') {
    document.addEventListener('DOMContentLoaded', buildPad);
  } else {
    buildPad();
  }
})();
