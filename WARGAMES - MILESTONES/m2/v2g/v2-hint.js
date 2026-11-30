/**
 * WarGames M2 · v2 playtest fix: persistent controls strip.
 *
 * The Nov 30 playtest found 13 of 18 builds hid their controls once play began.
 * Each game-v2 build loads this with its own key list:
 *   <script src="../../../../v2-hint.js" data-keys="← → move · Space jump" data-pos="bl"></script>
 * data-pos: tl | tr | bl | br | bc | tc (default bc)
 * The strip appears after the player's first key press or click (so it never covers
 * the title card), stays bright for 10 s, then dims but never disappears.
 * Hidden on touch devices, where v2g-mobile.js already draws labelled buttons.
 */
(function () {
  'use strict';
  const el = document.currentScript;
  const keys = (el && el.getAttribute('data-keys')) || '';
  const pos = (el && el.getAttribute('data-pos')) || 'bc';
  if (!keys) return;
  const coarse = window.matchMedia && window.matchMedia('(pointer: coarse)').matches;
  if (coarse) return;

  const box = document.createElement('div');
  box.id = 'v2-hint';
  box.setAttribute('aria-live', 'polite');
  box.textContent = keys;
  const at = {
    tl: 'top:10px;left:12px;', tr: 'top:10px;right:12px;',
    bl: 'bottom:10px;left:12px;', br: 'bottom:10px;right:12px;',
    bc: 'bottom:10px;left:50%;transform:translateX(-50%);',
    tc: 'top:10px;left:50%;transform:translateX(-50%);'
  }[pos] || '';
  box.style.cssText = 'position:fixed;' + at +
    'z-index:9998;pointer-events:none;max-width:calc(100vw - 24px);' +
    'font:600 13px/1.3 ui-monospace,Menlo,Consolas,monospace;color:#fff;' +
    'background:rgba(10,10,14,0.72);border:1px solid rgba(255,255,255,0.28);' +
    'padding:6px 10px;border-radius:4px;letter-spacing:.02em;white-space:nowrap;' +
    'overflow:hidden;text-overflow:ellipsis;opacity:0;transition:opacity .35s ease;';

  let shown = false, dimTimer = 0;
  function show() {
    if (shown) return;
    shown = true;
    (document.body || document.documentElement).appendChild(box);
    requestAnimationFrame(() => { box.style.opacity = '0.95'; });
    dimTimer = setTimeout(() => { box.style.opacity = '0.55'; }, 10000);
  }
  // Brighten again whenever the player seems stuck (no input for 12 s).
  let idle = 0;
  function poke() {
    show();
    clearTimeout(idle);
    idle = setTimeout(() => { if (shown) box.style.opacity = '0.95'; }, 12000);
  }
  window.addEventListener('keydown', poke, true);
  window.addEventListener('pointerdown', poke, true);
  window.__v2hint = { set(text) { box.textContent = text; } };
})();
