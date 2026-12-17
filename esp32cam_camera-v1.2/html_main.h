#ifndef HTML_MAIN_H
#define HTML_MAIN_H

const char INDEX_HTML[] PROGMEM = R"rawhtml(
<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1, maximum-scale=1, viewport-fit=cover">
<title>Charm-Cam</title>
<link rel="icon" href="data:image/svg+xml,<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 32 32'><rect width='32' height='32' rx='6' fill='%2309090B'/><rect x='3' y='11' width='26' height='17' rx='3' fill='%23F05A24'/><circle cx='16' cy='19' r='6' fill='%2309090B'/><circle cx='16' cy='19' r='3.5' fill='%23F4F4F1'/><rect x='10' y='7' width='9' height='5' rx='2' fill='%23F05A24'/></svg>">
<style>
:root{
  --bg:#09090B;
  --surface:#121215;
  --surface-2:#19191D;
  --hairline:#27272C;
  --hairline-strong:#3A3A42;
  --ink:#F4F4F1;
  --ink-2:#A1A1A8;
  --ink-muted:#6E6E77;
  --shutter:#F05A24;
  --tungsten:#E5A93C;
  --sd-ok:#34C77B;
  --danger:#E5484D;
  --ff-ui:-apple-system,BlinkMacSystemFont,"Segoe UI",Roboto,Helvetica,Arial,sans-serif;
  --ff-mono:ui-monospace,SFMono-Regular,Menlo,Consolas,monospace;
}
*{box-sizing:border-box;margin:0;padding:0;-webkit-tap-highlight-color:transparent}
html,body{height:100%;background:var(--bg);color:var(--ink);font-family:var(--ff-ui);-webkit-font-smoothing:antialiased;overflow-x:hidden}
button,input,select{font-family:inherit;color:inherit}

.app{max-width:440px;min-height:100dvh;margin:0 auto;display:flex;flex-direction:column;background:var(--bg);border-left:1px solid var(--hairline);border-right:1px solid var(--hairline)}
@media(max-width:440px){.app{border-left:none;border-right:none}}

.topbar{height:52px;flex-shrink:0;background:var(--surface);border-bottom:1px solid var(--hairline);padding:0 16px;display:flex;align-items:center;justify-content:space-between;position:sticky;top:0;z-index:20}
.brand{display:flex;align-items:center;gap:10px}
.wordmark{font-size:16px;font-weight:600;letter-spacing:-.01em;color:var(--ink)}
.mode-tag{background:var(--surface-2);color:var(--ink-2);border-radius:4px;padding:3px 8px;font-size:11px;font-weight:500}
.topbar-right{display:flex;align-items:center;gap:10px}
.sd-pill{display:flex;align-items:center;gap:6px;font-size:12px;font-weight:500;color:var(--ink-2)}
.sd-dot{width:6px;height:6px;border-radius:50%;background:var(--sd-ok);flex-shrink:0}
.sd-dot.warn{background:var(--tungsten)}
.sd-dot.err{background:var(--danger)}
.icon-hit{width:36px;height:36px;border-radius:8px;border:none;background:var(--surface-2);color:var(--ink-2);display:flex;align-items:center;justify-content:center;cursor:pointer;transition:background .15s,color .15s}
.icon-hit:hover,.icon-hit:active{background:#232329;color:var(--ink)}

.main{flex:1;display:flex;flex-direction:column}
.screen{display:none;flex:1;flex-direction:column}
.screen.active{display:flex}

.vf{position:relative;width:100%;aspect-ratio:4/3;background:#000;overflow:hidden;flex-shrink:0;cursor:pointer}
.vf img{width:100%;height:100%;object-fit:cover;display:block;opacity:0;transition:opacity .22s ease}
.vf img.ready{opacity:1}
.vf-grid{position:absolute;inset:0;pointer-events:none;z-index:2}
.vf-grid::before{content:'';position:absolute;inset:0;background:
  linear-gradient(to right,transparent 33.2%,rgba(255,255,255,.08) 33.3%,transparent 33.5%,transparent 66.5%,rgba(255,255,255,.08) 66.6%,transparent 66.8%),
  linear-gradient(to bottom,transparent 33.2%,rgba(255,255,255,.08) 33.3%,transparent 33.5%,transparent 66.5%,rgba(255,255,255,.08) 66.6%,transparent 66.8%)}
.vf-corners{position:absolute;inset:14px;pointer-events:none;z-index:3}
.vf-corners span{position:absolute;width:14px;height:14px;border-color:rgba(244,244,241,.55);border-style:solid;border-width:0}
.vf-corners .tl{top:0;left:0;border-top-width:1.5px;border-left-width:1.5px}
.vf-corners .tr{top:0;right:0;border-top-width:1.5px;border-right-width:1.5px}
.vf-corners .bl{bottom:0;left:0;border-bottom-width:1.5px;border-left-width:1.5px}
.vf-corners .br{bottom:0;right:0;border-bottom-width:1.5px;border-right-width:1.5px}
.vf-pill{position:absolute;top:16px;z-index:4;background:rgba(9,9,11,.82);color:var(--ink);border-radius:4px;padding:4px 10px;font-size:12px;font-weight:600;pointer-events:none}
.vf-pill.left{left:18px}
.vf-pill.right{right:18px;font-family:var(--ff-mono)}
.vf-empty{position:absolute;inset:0;z-index:1;display:flex;flex-direction:column;align-items:center;justify-content:center;gap:8px;color:var(--ink-muted);font-size:13px}
.vf-shimmer{position:absolute;inset:0;z-index:5;display:none;background:linear-gradient(110deg,#09090B 25%,#18181D 45%,#09090B 65%);background-size:200% 100%;animation:shimmer 1.1s linear infinite}
.vf-shimmer.active{display:block}
@keyframes shimmer{0%{background-position:200% 0}100%{background-position:-200% 0}}
.vf-flash{position:absolute;inset:0;background:#fff;opacity:0;z-index:8;pointer-events:none;transition:opacity .06s}
.vf-flash.active{opacity:.85}
.vf-countdown{position:absolute;inset:0;z-index:9;background:rgba(9,9,11,.7);display:none;align-items:center;justify-content:center}
.vf-countdown.active{display:flex}
.countdown-card{width:204px;background:rgba(18,18,21,.94);border:1px solid var(--hairline-strong);border-radius:12px;padding:16px;display:flex;flex-direction:column;align-items:center;gap:8px;text-align:center}
.timer-ring{width:48px;height:48px;border-radius:50%;background:#1E1410;border:2.5px solid var(--shutter);display:flex;align-items:center;justify-content:center;font-family:var(--ff-mono);font-size:13px;font-weight:700;color:var(--ink)}
.countdown-title{font-size:15px;font-weight:600;color:var(--ink)}
.countdown-sub{font-size:12px;color:var(--ink-2)}

.gauge{height:52px;background:var(--bg);border-top:1px solid var(--hairline);border-bottom:1px solid var(--hairline);padding:5px 12px;display:flex;flex-direction:column;justify-content:space-between;flex-shrink:0}
.sprockets{display:flex;justify-content:space-between;gap:4px}
.sprockets span{width:10px;height:4px;border-radius:1px;background:#222227}
.gauge-nums{display:flex;align-items:center;justify-content:space-between;padding:0 6px}
.gauge-tick{font-family:var(--ff-mono);font-size:11px;color:var(--ink-muted);padding:1px 7px;border-radius:3px;min-width:26px;text-align:center}
.gauge-tick.exposed{color:var(--ink)}
.gauge-tick.current{background:var(--shutter);color:#09090B;font-weight:700}

.ctrl-strip{height:52px;background:var(--surface);border-bottom:1px solid var(--hairline);padding:0 16px;display:flex;align-items:center;justify-content:space-between;gap:8px;flex-shrink:0}
.seg-pair{display:flex;align-items:center;gap:8px}
.seg-label{font-size:12px;font-weight:500;color:var(--ink-2)}
.seg-track{background:var(--surface-2);border:1px solid var(--hairline);border-radius:6px;padding:2px;display:flex;gap:2px}
.seg-opt{border:none;background:transparent;color:var(--ink-2);font-size:12px;font-weight:400;padding:5px 9px;border-radius:4px;cursor:pointer;transition:background .12s,color .12s}
.seg-opt.active{background:#2B2B32;color:var(--ink);font-weight:600}
.seg-opt.active.tungsten{color:var(--tungsten)}

.shutter-stage{flex:1;padding:14px 20px 16px;display:flex;flex-direction:column;justify-content:space-between;gap:12px}
.sensor-row{display:flex;align-items:center;justify-content:space-between;font-family:var(--ff-mono);font-size:12px;color:var(--ink-2);min-height:36px}
.status-banner{display:none;align-items:center;gap:8px;background:var(--surface);border:1px solid var(--hairline);border-radius:8px;padding:9px 12px;font-size:13px;font-weight:500;color:var(--ink)}
.status-banner.active{display:flex}
.status-banner .dot{width:7px;height:7px;border-radius:50%;background:var(--shutter);flex-shrink:0}

.shutter-deck{display:flex;align-items:center;justify-content:space-between}
.thumb-shortcut{display:flex;flex-direction:column;align-items:center;gap:5px;background:none;border:none;cursor:pointer;min-width:56px}
.thumb-box{width:48px;height:48px;border-radius:6px;background:var(--surface);border:1px solid var(--hairline-strong);overflow:hidden;display:flex;align-items:center;justify-content:center}
.thumb-box img{width:100%;height:100%;object-fit:cover;display:none}
.thumb-box span{font-size:11px;color:var(--ink-muted)}
.thumb-caption{font-size:11px;color:var(--ink-2)}

.shutter-btn{width:78px;height:78px;border-radius:50%;background:var(--surface-2);border:3px solid var(--hairline-strong);display:flex;align-items:center;justify-content:center;cursor:pointer;transition:transform .1s,border-color .15s}
.shutter-btn:active{transform:scale(.95)}
.shutter-btn.firing{border-color:var(--shutter)}
.shutter-btn:disabled{opacity:.55;cursor:not-allowed}
.shutter-inner{width:60px;height:60px;border-radius:50%;background:var(--ink);display:flex;align-items:center;justify-content:center;transition:background .15s}
.shutter-btn.firing .shutter-inner{background:var(--shutter)}
.shutter-dot{width:8px;height:8px;border-radius:50%;background:var(--shutter)}
.shutter-btn.firing .shutter-dot{background:var(--ink)}

.exp-readout{min-width:56px;text-align:right}
.exp-pair{display:flex;align-items:baseline;justify-content:flex-end;gap:4px;font-family:var(--ff-mono)}
.exp-cur{font-size:28px;font-weight:700;line-height:1;color:var(--ink)}
.exp-max{font-size:13px;color:var(--ink-2)}
.exp-lbl{font-size:11px;color:var(--ink-2);margin-top:2px}

.btn-secondary{height:44px;width:100%;border-radius:8px;background:var(--surface);border:1px solid var(--hairline-strong);color:var(--ink);font-size:14px;font-weight:600;cursor:pointer;transition:background .15s,opacity .15s}
.btn-secondary:hover{background:var(--surface-2)}
.btn-secondary:disabled{opacity:.42;cursor:not-allowed}
.btn-primary{height:46px;width:100%;border-radius:8px;background:var(--ink);border:none;color:#09090B;font-size:14px;font-weight:600;cursor:pointer;transition:opacity .15s}
.btn-primary:disabled{opacity:.35;cursor:not-allowed}

.page-body{flex:1;padding:16px 16px 20px;display:flex;flex-direction:column;gap:12px}
.page-head{display:flex;align-items:center;justify-content:space-between;gap:10px}
.page-title{font-size:22px;font-weight:600;line-height:1.2;color:var(--ink)}
.page-sub{font-size:13px;color:var(--ink-2);margin-top:2px}

.resume-bar{display:none;align-items:center;justify-content:space-between;background:var(--surface);border:1px solid var(--hairline);border-radius:8px;padding:10px 12px}
.resume-bar.active{display:flex}
.resume-left{display:flex;align-items:center;gap:8px;font-size:12px;font-weight:500;color:var(--ink)}
.resume-left .dot{width:7px;height:7px;border-radius:50%;background:var(--tungsten)}
.resume-link{background:none;border:none;color:var(--shutter);font-size:12px;font-weight:600;cursor:pointer;padding:4px 6px}

.film-grid{display:grid;grid-template-columns:repeat(2,1fr);gap:8px}
.film-tile{background:var(--surface);border:1px solid var(--hairline);border-radius:10px;padding:10px;display:flex;align-items:center;gap:10px;text-align:left;cursor:pointer;transition:border-color .15s,background .15s}
.film-tile:hover{background:var(--surface-2)}
.film-tile.selected{background:var(--surface-2);border-color:var(--shutter);box-shadow:inset 0 0 0 .5px var(--shutter)}
.canister-box{width:42px;height:38px;flex-shrink:0;display:flex;align-items:center;justify-content:center}
.film-tile-name{font-size:14px;font-weight:600;color:var(--ink);line-height:1.25}
.film-tile-note{font-size:11px;color:var(--ink-2);line-height:1.3;margin-top:2px}

.chip-cta{height:36px;padding:0 14px;border-radius:8px;border:none;background:var(--ink);color:#09090B;font-size:13px;font-weight:600;cursor:pointer;white-space:nowrap}
.chip-ghost{height:36px;padding:0 12px;border-radius:8px;border:1px solid var(--hairline);background:var(--surface);color:var(--ink);font-size:13px;font-weight:500;cursor:pointer;white-space:nowrap}
.archive-list{display:flex;flex-direction:column;gap:10px}
.roll-row{background:var(--surface);border:1px solid var(--hairline);border-radius:10px;padding:12px;display:flex;flex-direction:column;gap:10px;cursor:pointer;position:relative;transition:border-color .15s}
.roll-row:hover{border-color:var(--hairline-strong)}
.roll-row-top{display:flex;align-items:center;justify-content:space-between;gap:10px}
.roll-row-left{display:flex;align-items:center;gap:10px;min-width:0}
.roll-row-title{font-size:15px;font-weight:600;color:var(--ink);white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
.roll-row-sub{font-family:var(--ff-mono);font-size:12px;color:var(--ink-2);margin-top:2px;display:flex;gap:10px}
.more-btn{width:36px;height:36px;border-radius:8px;border:none;background:var(--surface-2);color:var(--ink-2);display:flex;align-items:center;justify-content:center;cursor:pointer;flex-shrink:0}
.contact-strip{background:var(--bg);border:1px solid var(--hairline);border-radius:6px;padding:5px;display:grid;grid-template-columns:repeat(4,1fr);gap:4px}
.contact-cell{aspect-ratio:4/3;border-radius:3px;background:#1A1612;overflow:hidden}
.contact-cell img{width:100%;height:100%;object-fit:cover;display:block}
.empty-state{padding:36px 16px;text-align:center;color:var(--ink-muted);font-size:13px;border:1px dashed var(--hairline);border-radius:10px}

.gallery-grid{display:grid;grid-template-columns:repeat(3,1fr);gap:6px}
.thumb-card{aspect-ratio:4/3;border-radius:6px;background:var(--surface);border:1px solid var(--hairline);overflow:hidden;cursor:pointer}
.thumb-card img{width:100%;height:100%;object-fit:cover;display:block}

.set-section{display:flex;flex-direction:column;gap:6px}
.set-label{font-size:12px;font-weight:600;color:var(--ink-2)}
.set-group{background:var(--surface);border:1px solid var(--hairline);border-radius:10px;overflow:hidden}
.set-row{min-height:46px;padding:9px 14px;display:flex;align-items:center;justify-content:space-between;gap:12px;border-bottom:1px solid var(--hairline)}
.set-row:last-child{border-bottom:none}
.set-name{font-size:14px;font-weight:500;color:var(--ink)}
.set-input{width:165px;text-align:right;background:transparent;border:none;border-bottom:1px solid transparent;color:var(--ink-2);font-family:var(--ff-mono);font-size:13px;padding:4px 2px;outline:none}
.set-input:focus{color:var(--ink);border-bottom-color:var(--shutter)}
.switch{width:44px;height:26px;border-radius:999px;background:var(--surface-2);border:1px solid var(--hairline);padding:2px;display:flex;align-items:center;cursor:pointer;transition:background .15s,border-color .15s}
.switch.on{background:var(--shutter);border-color:var(--shutter);justify-content:flex-end}
.switch-thumb{width:20px;height:20px;border-radius:50%;background:#fff}
.ota-row{height:44px;border-radius:8px;background:var(--surface);border:1px solid var(--hairline);padding:0 14px;display:flex;align-items:center;justify-content:space-between;text-decoration:none;color:var(--ink);font-size:13px;font-weight:500}
.ota-row span:last-child{font-family:var(--ff-mono);font-size:12px;color:var(--ink-2)}

.darkroom{flex:1;display:flex;flex-direction:column;align-items:center;justify-content:center;gap:10px;padding:32px;text-align:center}
.darkroom-ring{width:56px;height:56px;border-radius:50%;border:2px solid var(--hairline-strong);border-top-color:var(--shutter);animation:spin 1s linear infinite;margin-bottom:6px}
@keyframes spin{to{transform:rotate(360deg)}}
.darkroom h2{font-size:20px;font-weight:600;color:var(--ink)}
.darkroom p{font-size:13px;color:var(--ink-2);line-height:1.5}

.bottomnav{height:60px;flex-shrink:0;background:var(--surface);border-top:1px solid var(--hairline);padding:4px 8px 6px;display:flex;align-items:center;justify-content:space-around;position:sticky;bottom:0;z-index:20}
.nav-btn{width:108px;height:48px;border-radius:8px;border:none;background:transparent;display:flex;flex-direction:column;align-items:center;justify-content:center;gap:3px;cursor:pointer;color:var(--ink-2)}
.nav-btn span{font-size:11px;font-weight:400}
.nav-btn.active{background:var(--surface-2);color:var(--ink)}
.nav-btn.active span{font-weight:600}
.nav-btn.active svg{stroke:var(--shutter)}

.lightbox{position:fixed;inset:0;background:#000;z-index:100;display:none;flex-direction:column;justify-content:space-between}
.lightbox.open{display:flex}
.lb-top{height:56px;padding:0 16px;display:flex;align-items:center;justify-content:space-between}
.lb-file{font-family:var(--ff-mono);font-size:13px;font-weight:600;color:var(--ink)}
.lb-idx{font-family:var(--ff-mono);font-size:11px;color:var(--ink-2);margin-top:2px}
.lb-stage{flex:1;display:flex;align-items:center;justify-content:center;background:#000;overflow:hidden}
.lb-stage img{width:100%;max-height:100%;object-fit:contain;display:block}
.lb-exif{display:flex;justify-content:space-between;padding:10px 20px;font-family:var(--ff-mono);font-size:12px;color:var(--ink-2)}
.lb-controls{background:var(--bg);border-top:1px solid var(--hairline);padding:14px 16px 20px;display:flex;flex-direction:column;gap:12px}
.lb-strip{display:flex;gap:6px;overflow-x:auto}
.lb-thumb{width:66px;height:48px;flex-shrink:0;border-radius:4px;border:1px solid var(--hairline);overflow:hidden;opacity:.62;cursor:pointer;padding:0;background:#121215}
.lb-thumb.active{border:2px solid var(--shutter);opacity:1}
.lb-thumb img{width:100%;height:100%;object-fit:cover;display:block}
.lb-row{display:flex;gap:8px}
.lb-row .btn-secondary{flex:1}
.btn-danger{width:96px;height:46px;border-radius:8px;background:#241214;border:1px solid #5C2327;color:#F58A8E;font-size:14px;font-weight:600;cursor:pointer}
.lb-row a.btn-primary{flex:1;display:flex;align-items:center;justify-content:center;text-decoration:none}

.modal-back{position:fixed;inset:0;background:rgba(0,0,0,.78);z-index:140;display:none;align-items:center;justify-content:center;padding:20px}
.modal-back.open{display:flex}
.modal-card{width:100%;max-width:340px;background:var(--surface);border:1px solid var(--hairline-strong);border-radius:12px;padding:18px;display:flex;flex-direction:column;gap:12px}
.modal-title{font-size:17px;font-weight:600;color:var(--ink)}
.modal-sub{font-family:var(--ff-mono);font-size:12px;color:var(--ink-2)}
.modal-input{width:100%;height:42px;border-radius:8px;border:1px solid var(--hairline-strong);background:var(--bg);color:var(--ink);font-family:var(--ff-mono);font-size:13px;padding:0 12px;outline:none}
.modal-input:focus{border-color:var(--shutter)}
.modal-actions{display:flex;gap:8px}
.modal-actions button{flex:1}

#toast{position:fixed;bottom:76px;left:50%;transform:translateX(-50%) translateY(20px);background:var(--surface-2);border:1px solid var(--hairline-strong);color:var(--ink);font-size:12px;font-weight:500;padding:10px 16px;border-radius:8px;opacity:0;pointer-events:none;transition:opacity .2s,transform .2s;z-index:200;white-space:nowrap}
#toast.show{opacity:1;transform:translateX(-50%) translateY(0)}
</style>
</head>
<body>
<div class="app">
  <header class="topbar">
    <div class="brand">
      <div class="wordmark">Charm-Cam</div>
      <div class="mode-tag" id="mode-tag">Analog</div>
    </div>
    <div class="topbar-right">
      <div class="sd-pill">
        <span class="sd-dot" id="status-dot"></span>
        <span id="status-text">SD Ready</span>
      </div>
      <button class="icon-hit" onclick="openSettings()" aria-label="Settings">
        <svg width="16" height="16" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.6" stroke-linecap="round" stroke-linejoin="round"><circle cx="12" cy="12" r="3"/><path d="M19.4 15a1.65 1.65 0 0 0 .33 1.82l.06.06a2 2 0 1 1-2.83 2.83l-.06-.06a1.65 1.65 0 0 0-1.82-.33 1.65 1.65 0 0 0-1 1.51V21a2 2 0 1 1-4 0v-.09A1.65 1.65 0 0 0 9 19.4a1.65 1.65 0 0 0-1.82.33l-.06.06a2 2 0 1 1-2.83-2.83l.06-.06a1.65 1.65 0 0 0 .33-1.82 1.65 1.65 0 0 0-1.51-1H3a2 2 0 1 1 0-4h.09A1.65 1.65 0 0 0 4.6 9a1.65 1.65 0 0 0-.33-1.82l-.06-.06a2 2 0 1 1 2.83-2.83l.06.06a1.65 1.65 0 0 0 1.82.33H9a1.65 1.65 0 0 0 1-1.51V3a2 2 0 1 1 4 0v.09a1.65 1.65 0 0 0 1 1.51 1.65 1.65 0 0 0 1.82-.33l.06-.06a2 2 0 1 1 2.83 2.83l-.06.06a1.65 1.65 0 0 0-.33 1.82V9c.26.6.85 1 1.51 1H21a2 2 0 1 1 0 4h-.09c-.66 0-1.25.4-1.51 1z"/></svg>
      </button>
    </div>
  </header>

  <main class="main">
    <section class="screen" id="screen-shoot">
      <div class="vf" id="viewfinder" onclick="handleVfClick()">
        <div class="vf-empty" id="vf-empty">No exposure yet</div>
        <img id="preview-img" src="" alt="Latest exposure">
        <div class="vf-grid"></div>
        <div class="vf-corners"><span class="tl"></span><span class="tr"></span><span class="bl"></span><span class="br"></span></div>
        <div class="vf-pill left" id="vf-film-pill">Kodak</div>
        <div class="vf-pill right" id="vf-frame-pill">#00</div>
        <div class="vf-shimmer" id="vf-shimmer"></div>
        <div class="vf-flash" id="vf-flash"></div>
        <div class="vf-countdown" id="vf-countdown">
          <div class="countdown-card">
            <div class="timer-ring" id="cd-timer">0.5s</div>
            <div class="countdown-title">Hold steady</div>
            <div class="countdown-sub" id="cd-sub">Capturing frame</div>
          </div>
        </div>
      </div>

      <div class="gauge" id="film-gauge">
        <div class="sprockets" id="sprockets-top"></div>
        <div class="gauge-nums" id="gauge-nums"></div>
        <div class="sprockets" id="sprockets-bot"></div>
      </div>

      <div class="ctrl-strip">
        <div class="seg-pair">
          <span class="seg-label">Flash</span>
          <div class="seg-track">
            <button class="seg-opt active tungsten" id="flash-auto-btn" onclick="setFlashQuick(true)">Auto</button>
            <button class="seg-opt" id="flash-off-btn" onclick="setFlashQuick(false)">Off</button>
          </div>
        </div>
        <div class="seg-pair">
          <span class="seg-label">Delay</span>
          <div class="seg-track">
            <button class="seg-opt" id="delay-0-btn" onclick="setDelayQuick(0)">Off</button>
            <button class="seg-opt active" id="delay-500-btn" onclick="setDelayQuick(500)">0.5s</button>
            <button class="seg-opt" id="delay-2000-btn" onclick="setDelayQuick(2000)">2s</button>
          </div>
        </div>
      </div>

      <div class="shutter-stage">
        <div class="sensor-row" id="sensor-row">
          <span id="readout-res">UXGA 1600x1200</span>
          <span id="readout-gain">ISO 64x</span>
        </div>
        <div class="status-banner" id="capture-banner">
          <span class="dot"></span>
          <span id="capture-banner-msg">Stabilizing sensor before exposure</span>
        </div>

        <div class="shutter-deck">
          <button class="thumb-shortcut" onclick="handleVfClick()" type="button">
            <div class="thumb-box">
              <img id="latest-thumb" src="" alt="Latest">
              <span id="latest-empty">Empty</span>
            </div>
            <span class="thumb-caption">Latest</span>
          </button>

          <button class="shutter-btn" id="shutter-btn" onclick="capture()" aria-label="Shutter">
            <span class="shutter-inner"><span class="shutter-dot"></span></span>
          </button>

          <div class="exp-readout">
            <div class="exp-pair">
              <span class="exp-cur" id="frames-taken">00</span>
              <span class="exp-max" id="frames-max">/36</span>
            </div>
            <div class="exp-lbl" id="exp-lbl">Exposed</div>
          </div>
        </div>

        <button class="btn-secondary" id="develop-btn" disabled onclick="goToDevelop()">Develop roll (0 shots)</button>
      </div>
    </section>

    <section class="screen active" id="screen-load">
      <div class="page-body">
        <div>
          <h1 class="page-title" id="load-title">Load film</h1>
          <p class="page-sub" id="load-sub">Choose a 36-exposure stock for the sensor</p>
        </div>

        <div class="resume-bar" id="resume-bar">
          <div class="resume-left">
            <span class="dot"></span>
            <span id="resume-msg">Active roll in progress</span>
          </div>
          <button class="resume-link" onclick="showScreen('screen-shoot')">Resume</button>
        </div>

        <div class="film-grid" id="roll-grid"></div>
        <div style="flex:1"></div>
        <button class="btn-primary" id="load-btn" disabled onclick="loadRoll()">Select a film</button>
      </div>
    </section>

    <section class="screen" id="screen-dark">
      <div class="darkroom">
        <div class="darkroom-ring"></div>
        <h2>Developing roll</h2>
        <p>Moving exposed frames into the archive.<br>Keep camera powered on.</p>
      </div>
    </section>

    <section class="screen" id="screen-archive">
      <div class="page-body">
        <div class="page-head">
          <div>
            <h1 class="page-title">Roll archive</h1>
            <p class="page-sub" id="archive-sub">0 developed rolls on SD card</p>
          </div>
          <button class="chip-cta" onclick="goToLoadScreen()">+ New roll</button>
        </div>
        <div class="archive-list" id="archive-list"></div>
        <div class="empty-state" id="archive-empty" style="display:none">No developed rolls yet</div>
      </div>
    </section>

    <section class="screen" id="screen-gallery">
      <div class="page-body">
        <div class="page-head">
          <div>
            <h1 class="page-title" id="gallery-title">Developed roll</h1>
            <p class="page-sub" id="gallery-sub"></p>
          </div>
          <div style="display:flex;gap:6px">
            <button class="chip-ghost" id="gallery-more-btn" onclick="openRollSheet(currentGalleryDir, document.getElementById('gallery-title').textContent)" style="display:none">•••</button>
            <button class="chip-cta" onclick="goToLoadScreen()">+ New roll</button>
          </div>
        </div>
        <div class="gallery-grid" id="gallery-grid"></div>
      </div>
    </section>

    <section class="screen" id="screen-settings">
      <div class="page-body">
        <h1 class="page-title">Settings</h1>

        <div class="set-section">
          <div class="set-label">Capture &amp; Anti-Blur</div>
          <div class="set-group">
            <div class="set-row">
              <span class="set-name">Mode</span>
              <div class="seg-track">
                <button class="seg-opt" id="set-mode-analog" onclick="setSettingField('mode','analog')">Analog</button>
                <button class="seg-opt" id="set-mode-digital" onclick="setSettingField('mode','digital')">Digital</button>
              </div>
            </div>
            <div class="set-row">
              <span class="set-name">Anti-shake</span>
              <div class="seg-track">
                <button class="seg-opt" id="set-delay-0" onclick="setSettingField('delayMs',0)">Off</button>
                <button class="seg-opt" id="set-delay-500" onclick="setSettingField('delayMs',500)">0.5s</button>
                <button class="seg-opt" id="set-delay-2000" onclick="setSettingField('delayMs',2000)">2s</button>
              </div>
            </div>
            <div class="set-row">
              <span class="set-name">Resolution</span>
              <div class="seg-track">
                <button class="seg-opt" id="set-res-uxga" onclick="setSettingField('res','uxga')">UXGA</button>
                <button class="seg-opt" id="set-res-sxga" onclick="setSettingField('res','sxga')">SXGA</button>
              </div>
            </div>
            <div class="set-row">
              <span class="set-name">Low-light gain</span>
              <div class="seg-track">
                <button class="seg-opt" id="set-gain-16x" onclick="setSettingField('gain','16x')">16x</button>
                <button class="seg-opt" id="set-gain-64x" onclick="setSettingField('gain','64x')">64x</button>
              </div>
            </div>
            <div class="set-row">
              <span class="set-name">Flash LED</span>
              <button class="switch" id="set-flash-switch" onclick="toggleFlashSetting()" type="button" aria-label="Toggle flash LED">
                <span class="switch-thumb"></span>
              </button>
            </div>
          </div>
        </div>

        <div class="set-section">
          <div class="set-label">Wi-Fi Access Point</div>
          <div class="set-group">
            <div class="set-row">
              <span class="set-name">Network name</span>
              <input id="ssid-input" class="set-input" maxlength="32" type="text" placeholder="Charm-Cam">
            </div>
            <div class="set-row">
              <span class="set-name">Password</span>
              <input id="password-input" class="set-input" maxlength="63" type="text" placeholder="camera123">
            </div>
          </div>
        </div>

        <div style="flex:1"></div>
        <button class="btn-primary" onclick="saveSettings()">Save settings</button>
        <a class="ota-row" href="/update" target="_blank">
          <span>Firmware update</span>
          <span>/update</span>
        </a>
      </div>
    </section>
  </main>

  <nav class="bottomnav">
    <button class="nav-btn" id="nav-shoot" onclick="goShootTab()">
      <svg width="18" height="18" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.75" stroke-linecap="round" stroke-linejoin="round"><path d="M4 8h3l2-2h6l2 2h3v10H4V8z"/><circle cx="12" cy="13" r="3.5"/></svg>
      <span>Shoot</span>
    </button>
    <button class="nav-btn" id="nav-rolls" onclick="goToArchive()">
      <svg width="18" height="18" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.75" stroke-linecap="round" stroke-linejoin="round"><rect x="4" y="4" width="16" height="16" rx="2"/><path d="M9 9h2v2H9zm4 0h2v2h-2zm-4 4h2v2H9zm4 0h2v2h-2z"/></svg>
      <span>Rolls</span>
    </button>
    <button class="nav-btn" id="nav-settings" onclick="openSettings()">
      <svg width="18" height="18" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.75" stroke-linecap="round" stroke-linejoin="round"><path d="M4 7h16M4 12h16M4 17h16"/></svg>
      <span>Settings</span>
    </button>
  </nav>
</div>

<div class="lightbox" id="lightbox">
  <div class="lb-top">
    <div>
      <div class="lb-file" id="lb-name"></div>
      <div class="lb-idx" id="lb-idx"></div>
    </div>
    <button class="chip-ghost" onclick="closeLightbox()">Close</button>
  </div>
  <div class="lb-stage">
    <img id="lb-img" src="" alt="">
  </div>
  <div class="lb-exif">
    <span id="lb-res">1600x1200</span>
    <span id="lb-flash">Auto flash</span>
    <span id="lb-delay">0.5s delay</span>
  </div>
  <div class="lb-controls">
    <div class="lb-strip" id="lb-strip"></div>
    <div class="lb-row" id="lb-nav-row">
      <button class="btn-secondary" id="lb-prev" onclick="stepLightbox(-1)">Previous</button>
      <button class="btn-secondary" id="lb-next" onclick="stepLightbox(1)">Next</button>
    </div>
    <div class="lb-row">
      <a id="lb-dl" href="#" class="btn-primary" download>Download JPG</a>
      <button id="lb-delete" class="btn-danger" onclick="deleteCurrentPhoto()">Delete</button>
    </div>
  </div>
</div>

<div class="modal-back" id="sheet-modal" onclick="if(event.target===this)closeRollSheet()">
  <div class="modal-card">
    <div class="modal-title" id="sheet-title">Roll options</div>
    <div class="modal-sub" id="sheet-sub"></div>
    <button class="btn-secondary" onclick="sheetOpenRename()">Rename roll</button>
    <button class="btn-danger" style="width:100%" onclick="sheetDeleteRoll()">Delete roll</button>
    <button class="chip-ghost" style="height:42px;width:100%" onclick="closeRollSheet()">Cancel</button>
  </div>
</div>

<div class="modal-back" id="rename-modal" onclick="if(event.target===this)closeRenameModal()">
  <div class="modal-card">
    <div class="modal-title">Rename roll</div>
    <div class="modal-sub" id="rename-current"></div>
    <input id="rename-input" class="modal-input" type="text" maxlength="31" placeholder="summer_street" autocomplete="off" autocapitalize="off" spellcheck="false" onkeydown="if(event.key==='Enter')submitRename()">
    <div class="modal-actions">
      <button class="chip-ghost" style="height:44px" onclick="closeRenameModal()">Cancel</button>
      <button class="btn-primary" style="height:44px" onclick="submitRename()">Save name</button>
    </div>
  </div>
</div>

<div id="toast"></div>

<script>
const FILMS = [
  { id:'natural',  name:'Natural',   note:'True to life',   sensor:{brightness:1,saturation:0,contrast:0,effect:0} },
  { id:'kodak',    name:'Kodak',     note:'Warm sepia',     sensor:{brightness:1,saturation:2,contrast:1,effect:6} },
  { id:'ilford',   name:'Ilford',    note:'B&W contrast',   sensor:{brightness:0,saturation:-2,contrast:2,effect:2} },
  { id:'velvia',   name:'Velvia',    note:'Vivid color',    sensor:{brightness:0,saturation:2,contrast:2,effect:0} },
  { id:'faded',    name:'Faded',     note:'Washed sepia',   sensor:{brightness:2,saturation:-1,contrast:-1,effect:6} },
  { id:'cyano',    name:'Cyanotype', note:'Blueprint blue', sensor:{brightness:0,saturation:1,contrast:1,effect:5} },
  { id:'redscale', name:'Redscale',  note:'Expired reds',   sensor:{brightness:0,saturation:2,contrast:1,effect:3} },
  { id:'xpro',     name:'X-Pro',     note:'Green cast',     sensor:{brightness:-1,saturation:2,contrast:2,effect:4} }
];

const FILM_SVGS = {
  natural:  `<svg width="100%" height="100%" xmlns="http://www.w3.org/2000/svg" id="film_natural" version="1.1" viewBox="0 0 800 800"><path d="m381.34 115.97 84.35 39.09 189.28 3.92 128.2-36.84 4.12 52.8-2.75 442.97-.68 64.46L739 729.69 595.29 762.6l-166.63-30.17-47.32-46.63z" style="fill:#fff"/><ellipse cx="581.23" cy="105.03" style="fill:#353535" rx="199.89" ry="66.55"/><path d="m375.86 510.94-292.8 3.43-30.17-36.34 2.74-187.2 27.43-37.72 284.28-2.05 14 10.89z" style="fill:#1e1e1e"/><path d="M360.09 141.34H11.06v489.6l364.11 6.17V532.2l-4.8-13.28H92.1l-27.71-21.49-4.65-44.81-.68-169.23 19.19-30.28 71.32-2.05h231.77V141.34z" style="fill:#353535"/><path d="M583.67 771.16c-121.3 0-216.33-45.69-216.33-104.02V644.7H11.54C5.17 644.7 0 639.54 0 633.16V137.7c0-6.37 5.16-11.54 11.54-11.54h355.8v-25.5c0-47.15 108.83-71.82 216.33-71.82S800 53.51 800 100.66v566.47c0 58.33-95.02 104.02-216.33 104.02Zm-193.25-636.3v532.27c0 39.09 77.65 80.95 193.25 80.95s193.25-41.85 193.25-80.95V134.86c-37.62 24.8-115.78 37.62-193.25 37.62s-155.63-12.81-193.25-37.62M23.08 621.62h344.27v-93.36H95.32c-27.63 0-50.11-22.48-50.11-50.11V288.99c0-27.63 22.48-50.11 50.11-50.11h272.03v-89.65H23.08v472.38Zm72.24-359.67c-14.9 0-27.03 12.12-27.03 27.03v189.16c0 14.91 12.13 27.03 27.03 27.03h272.03V261.95zM583.67 51.92c-117.97 0-193.25 28.87-193.25 48.74s75.28 48.74 193.25 48.74 193.25-28.87 193.25-48.74-75.28-48.74-193.25-48.74M422.39 657.08c-6.37 0-11.54-5.16-11.54-11.54V183.12c0-6.37 5.16-11.54 11.54-11.54s11.54 5.16 11.54 11.54v462.43c0 6.37-5.17 11.54-11.54 11.54Zm-84.83-47.69h-50.78c-6.37 0-11.54-5.16-11.54-11.54v-44.59c0-6.37 5.16-11.54 11.54-11.54h50.78c6.37 0 11.54 5.16 11.54 11.54v44.59c0 6.37-5.16 11.54-11.54 11.54m-39.25-23.08h27.71V564.8h-27.71zm-77.71 23.08h-50.78c-6.37 0-11.54-5.16-11.54-11.54v-44.59c0-6.37 5.16-11.54 11.54-11.54h50.78c6.37 0 11.54 5.16 11.54 11.54v44.59c0 6.37-5.16 11.54-11.54 11.54m-39.25-23.08h27.71V564.8h-27.71zm-77.71 23.08H52.86c-6.37 0-11.54-5.16-11.54-11.54v-44.59c0-6.37 5.16-11.54 11.54-11.54h50.78c6.37 0 11.54 5.16 11.54 11.54v44.59c0 6.37-5.16 11.54-11.54 11.54m-39.25-23.08H92.1V564.8H64.39zm273.17-359.66h-50.78c-6.37 0-11.54-5.16-11.54-11.54v-44.59c0-6.37 5.16-11.54 11.54-11.54h50.78c6.37 0 11.54 5.16 11.54 11.54v44.59c0 6.37-5.16 11.54-11.54 11.54m-39.25-23.08h27.71v-21.51h-27.71zm-77.71 23.08h-50.78c-6.37 0-11.54-5.16-11.54-11.54v-44.59c0-6.37 5.16-11.54 11.54-11.54h50.78c6.37 0 11.54 5.16 11.54 11.54v44.59c0 6.37-5.16 11.54-11.54 11.54m-39.25-23.08h27.71v-21.51h-27.71zm-77.71 23.08H52.86c-6.37 0-11.54-5.16-11.54-11.54v-44.59c0-6.37 5.16-11.54 11.54-11.54h50.78c6.37 0 11.54 5.16 11.54 11.54v44.59c0 6.37-5.16 11.54-11.54 11.54m-39.25-23.08H92.1v-21.51H64.39zm519.28-70.85c-23.47 0-100.05-2.31-100.05-32.06S560.2 68.6 583.67 68.6s100.05 2.31 100.05 32.06-76.58 32.06-100.05 32.06m-71.3-32.06c11.44 4.16 36.01 8.98 71.3 8.98s59.87-4.82 71.3-8.98c-11.44-4.16-36.01-8.98-71.3-8.98s-59.87 4.82-71.3 8.98"/></svg>`,
  kodak:    `<svg width="100%" height="100%" xmlns="http://www.w3.org/2000/svg" id="film_kodak" version="1.1" viewBox="0 0 800 800"><path d="m381.34 115.97 84.35 39.09 189.28 3.92 128.2-36.84 4.12 52.8-2.75 442.97-.68 64.46L739 729.69 595.29 762.6l-166.63-30.17-47.32-46.63z" style="fill:#feb827"/><ellipse cx="581.23" cy="105.03" style="fill:#353535" rx="199.89" ry="66.55"/><path d="m375.86 510.94-292.8 3.43-30.17-36.34 2.74-187.2 27.43-37.72 284.28-2.05 14 10.89z" style="fill:#1e1e1e"/><path d="M360.09 141.34H11.06v489.6l364.11 6.17V532.2l-4.8-13.28H92.1l-27.71-21.49-4.65-44.81-.68-169.23 19.19-30.28 71.32-2.05h231.77V141.34z" style="fill:#353535"/><path d="M583.67 771.16c-121.3 0-216.33-45.69-216.33-104.02V644.7H11.54C5.17 644.7 0 639.54 0 633.16V137.7c0-6.37 5.16-11.54 11.54-11.54h355.8v-25.5c0-47.15 108.83-71.82 216.33-71.82S800 53.51 800 100.66v566.47c0 58.33-95.02 104.02-216.33 104.02Zm-193.25-636.3v532.27c0 39.09 77.65 80.95 193.25 80.95s193.25-41.85 193.25-80.95V134.86c-37.62 24.8-115.78 37.62-193.25 37.62s-155.63-12.81-193.25-37.62M23.08 621.62h344.27v-93.36H95.32c-27.63 0-50.11-22.48-50.11-50.11V288.99c0-27.63 22.48-50.11 50.11-50.11h272.03v-89.65H23.08v472.38Zm72.24-359.67c-14.9 0-27.03 12.12-27.03 27.03v189.16c0 14.91 12.13 27.03 27.03 27.03h272.03V261.95zM583.67 51.92c-117.97 0-193.25 28.87-193.25 48.74s75.28 48.74 193.25 48.74 193.25-28.87 193.25-48.74-75.28-48.74-193.25-48.74M422.39 657.08c-6.37 0-11.54-5.16-11.54-11.54V183.12c0-6.37 5.16-11.54 11.54-11.54s11.54 5.16 11.54 11.54v462.43c0 6.37-5.17 11.54-11.54 11.54Zm-84.83-47.69h-50.78c-6.37 0-11.54-5.16-11.54-11.54v-44.59c0-6.37 5.16-11.54 11.54-11.54h50.78c6.37 0 11.54 5.16 11.54 11.54v44.59c0 6.37-5.16 11.54-11.54 11.54m-39.25-23.08h27.71V564.8h-27.71zm-77.71 23.08h-50.78c-6.37 0-11.54-5.16-11.54-11.54v-44.59c0-6.37 5.16-11.54 11.54-11.54h50.78c6.37 0 11.54 5.16 11.54 11.54v44.59c0 6.37-5.16 11.54-11.54 11.54m-39.25-23.08h27.71V564.8h-27.71zm-77.71 23.08H52.86c-6.37 0-11.54-5.16-11.54-11.54v-44.59c0-6.37 5.16-11.54 11.54-11.54h50.78c6.37 0 11.54 5.16 11.54 11.54v44.59c0 6.37-5.16 11.54-11.54 11.54m-39.25-23.08H92.1V564.8H64.39zm273.17-359.66h-50.78c-6.37 0-11.54-5.16-11.54-11.54v-44.59c0-6.37 5.16-11.54 11.54-11.54h50.78c6.37 0 11.54 5.16 11.54 11.54v44.59c0 6.37-5.16 11.54-11.54 11.54m-39.25-23.08h27.71v-21.51h-27.71zm-77.71 23.08h-50.78c-6.37 0-11.54-5.16-11.54-11.54v-44.59c0-6.37 5.16-11.54 11.54-11.54h50.78c6.37 0 11.54 5.16 11.54 11.54v44.59c0 6.37-5.16 11.54-11.54 11.54m-39.25-23.08h27.71v-21.51h-27.71zm-77.71 23.08H52.86c-6.37 0-11.54-5.16-11.54-11.54v-44.59c0-6.37 5.16-11.54 11.54-11.54h50.78c6.37 0 11.54 5.16 11.54 11.54v44.59c0 6.37-5.16 11.54-11.54 11.54m-39.25-23.08H92.1v-21.51H64.39zm519.28-70.85c-23.47 0-100.05-2.31-100.05-32.06S560.2 68.6 583.67 68.6s100.05 2.31 100.05 32.06-76.58 32.06-100.05 32.06m-71.3-32.06c11.44 4.16 36.01 8.98 71.3 8.98s59.87-4.82 71.3-8.98c-11.44-4.16-36.01-8.98-71.3-8.98s-59.87 4.82-71.3 8.98"/><path d="M471.06 380.57s0 5.8 5.81 13.27l125.25 144.33s3.33 4.15 6.65 0c3.32-3.32 121.12-140.2 121.12-140.2s9.1-9.13 9.1-21.57v-84.6c0-14.93-13.26-20.76-23.22-20.76H492.62c-11.61 0-21.57 9.15-21.57 20.76v88.76Zm.78 175.52c.36 10.66 9.07 19.42 19.96 19.42h224.83c11.61.83 21.55-8.29 22.38-20.73V468.5c-1.66-9.95-11.59-4.97-11.59-4.97s-106.2 77.14-114.5 82.95c-9.12 7.47-16.6-.84-16.6-.84s-104.51-77.16-114.47-81.31c-9.95-4.15-9.94 6.65-9.94 6.65v82.95c-.05.73-.09 1.44-.07 2.15Z" style="fill:#ed1b2d"/><path d="M578.09 497.43h52.24v-14.95h-26.54l26.54-16.6v-17.4l-29.03 19.89-23.22-18.24v16.6l21.54 15.76h-21.54v14.95Zm.8-116.14H593c-1.66 2.49-1.65 5.79-1.65 9.1 0 14.1 9.11 18.28 19.89 18.28s20.73-5 20.73-18.28c0-4.15-1.64-7.47-4.13-10.78l2.49-.81v-10.78h-51.44zm0-58.9h51.44v-13.27h-19.08l19.08-11.62v-14.11l-24.06 14.11-14.92-12.43v13.27l13.27 10.78h-25.74v13.27Zm11.63 109.5c0 14.1 6.65 20.73 19.92 20.73 11.61 0 21.54-3.31 21.54-20.73 0-14.93-9.09-20.73-21.54-20.73-14.93 0-19.92 7.46-19.92 20.73m.84-70.52h11.59v-9.94c-2.49 0-4.13-2.5-4.13-5.81 0-4.98.82-5.79 4.97-6.62l3.33 14.92c1.66 6.64 7.45 10.78 12.43 10.78 5.81 0 12.43-4.14 12.43-12.43 0-6.64-4.12-12.45-5.78-14.11h4.13v-11.62H601.3c-7.47 0-9.94 7.49-9.94 14.95v19.89Zm7.46 70.52c0-6.64 8.31-6.65 11.62-6.65 4.15 0 12.43.01 12.43 6.65 0 7.47-8.28 7.46-12.43 7.46-2.49 0-11.62 0-11.62-7.46m.8-43.98c0-5.81 4.16-6.62 11.62-6.62 2.49 0 12.46-.02 12.46 6.62 0 7.47-9.98 7.49-12.46 7.49-2.49 0-11.62-.03-11.62-7.49m10.82-48.11s4.13-.83 6.62 0c3.32 0 5.81 3.33 5.81 6.65s-1.65 5.81-4.97 5.81-4.97-3.31-4.97-4.97c-.83-.83-2.49-5.83-2.49-7.49" style="fill:#feb827"/></svg>`,
  ilford:   `<svg width="100%" height="100%" xmlns="http://www.w3.org/2000/svg" id="film_ilford" version="1.1" viewBox="0 0 800 800"><path d="m381.34 115.97 84.35 39.09 189.28 3.92 128.2-36.84 4.12 52.8-2.75 442.97-.68 64.46L739 729.69 595.29 762.6l-166.63-30.17-47.32-46.63z" style="fill:#fff"/><ellipse cx="581.23" cy="105.03" style="fill:#353535" rx="199.89" ry="66.55"/><path d="m375.86 510.94-292.8 3.43-30.17-36.34 2.74-187.2 27.43-37.72 284.28-2.05 14 10.89z" style="fill:#1e1e1e"/><path d="M360.09 141.34H11.06v489.6l364.11 6.17V532.2l-4.8-13.28H92.1l-27.71-21.49-4.65-44.81-.68-169.23 19.19-30.28 71.32-2.05h231.77V141.34z" style="fill:#353535"/><path d="M583.67 771.16c-121.3 0-216.33-45.69-216.33-104.02V644.7H11.54C5.17 644.7 0 639.54 0 633.16V137.7c0-6.37 5.16-11.54 11.54-11.54h355.8v-25.5c0-47.15 108.83-71.82 216.33-71.82S800 53.51 800 100.66v566.47c0 58.33-95.02 104.02-216.33 104.02Zm-193.25-636.3v532.27c0 39.09 77.65 80.95 193.25 80.95s193.25-41.85 193.25-80.95V134.86c-37.62 24.8-115.78 37.62-193.25 37.62s-155.63-12.81-193.25-37.62M23.08 621.62h344.27v-93.36H95.32c-27.63 0-50.11-22.48-50.11-50.11V288.99c0-27.63 22.48-50.11 50.11-50.11h272.03v-89.65H23.08v472.38Zm72.24-359.67c-14.9 0-27.03 12.12-27.03 27.03v189.16c0 14.91 12.13 27.03 27.03 27.03h272.03V261.95zM583.67 51.92c-117.97 0-193.25 28.87-193.25 48.74s75.28 48.74 193.25 48.74 193.25-28.87 193.25-48.74-75.28-48.74-193.25-48.74M422.39 657.08c-6.37 0-11.54-5.16-11.54-11.54V183.12c0-6.37 5.16-11.54 11.54-11.54s11.54 5.16 11.54 11.54v462.43c0 6.37-5.17 11.54-11.54 11.54Zm-84.83-47.69h-50.78c-6.37 0-11.54-5.16-11.54-11.54v-44.59c0-6.37 5.16-11.54 11.54-11.54h50.78c6.37 0 11.54 5.16 11.54 11.54v44.59c0 6.37-5.16 11.54-11.54 11.54m-39.25-23.08h27.71V564.8h-27.71zm-77.71 23.08h-50.78c-6.37 0-11.54-5.16-11.54-11.54v-44.59c0-6.37 5.16-11.54 11.54-11.54h50.78c6.37 0 11.54 5.16 11.54 11.54v44.59c0 6.37-5.16 11.54-11.54 11.54m-39.25-23.08h27.71V564.8h-27.71zm-77.71 23.08H52.86c-6.37 0-11.54-5.16-11.54-11.54v-44.59c0-6.37 5.16-11.54 11.54-11.54h50.78c6.37 0 11.54 5.16 11.54 11.54v44.59c0 6.37-5.16 11.54-11.54 11.54m-39.25-23.08H92.1V564.8H64.39zm273.17-359.66h-50.78c-6.37 0-11.54-5.16-11.54-11.54v-44.59c0-6.37 5.16-11.54 11.54-11.54h50.78c6.37 0 11.54 5.16 11.54 11.54v44.59c0 6.37-5.16 11.54-11.54 11.54m-39.25-23.08h27.71v-21.51h-27.71zm-77.71 23.08h-50.78c-6.37 0-11.54-5.16-11.54-11.54v-44.59c0-6.37 5.16-11.54 11.54-11.54h50.78c6.37 0 11.54 5.16 11.54 11.54v44.59c0 6.37-5.16 11.54-11.54 11.54m-39.25-23.08h27.71v-21.51h-27.71zm-77.71 23.08H52.86c-6.37 0-11.54-5.16-11.54-11.54v-44.59c0-6.37 5.16-11.54 11.54-11.54h50.78c6.37 0 11.54 5.16 11.54 11.54v44.59c0 6.37-5.16 11.54-11.54 11.54m-39.25-23.08H92.1v-21.51H64.39zm519.28-70.85c-23.47 0-100.05-2.31-100.05-32.06S560.2 68.6 583.67 68.6s100.05 2.31 100.05 32.06-76.58 32.06-100.05 32.06m-71.3-32.06c11.44 4.16 36.01 8.98 71.3 8.98s59.87-4.82 71.3-8.98c-11.44-4.16-36.01-8.98-71.3-8.98s-59.87 4.82-71.3 8.98"/><path id="ILFORD" d="M552.45 444.9c-.23 9.18 1.94 18.59 6.14 25.87 6.04 12.07 18.24 21.33 30.57 24.95 4.48 1.38 9.28 2.04 14.11 1.96 7.94 0 15.91-1.95 22.47-5.23 12.16-5.61 22.47-17.37 26.52-29.79 5.08-13.88 2.75-31.17-4.83-43.24-9.75-15.53-26.05-24.22-44.16-24.3h-1.05c-9.75.08-18.19 3.1-25.87 8.1-9.66 6.12-17.28 15.6-20.9 25.87-1.84 4.85-2.87 10.3-3 15.81m3.26 221.57h94.98v-34.49h-94.98zm0-39.58h94.98v-61.66h-28.48v27.7h-66.5v33.97Zm0-64.93h94.98v-34.49h-32.92v-27.04h-24.69v27.04h-12.67v-30.31h-24.69v64.8Zm0-169.84h94.98v-32.4h-32.92l32.92-17.64v-76.43c-.17-7.93-1.07-15.88-3.92-22.86-5.77-15.87-22.72-24.58-38.67-25.87-17.07-1.99-33.33 2.36-44.03 15.81-4.83 6.39-7.93 15.76-8.36 24.04v49.64h91.58l-35.67 21.95-.78.39c-.08-.86-.22-1.36-.39-1.96-1.72-7.33-8.17-14.09-15.42-16.33-7.77-2.5-17.88-2.1-24.95 1.7-9.23 4.66-13.5 14.81-14.11 24.56l-.26 14.5v40.89Zm24.83-32.4c0-3.11-.04-6.43.13-9.54.17-2.84 2.34-5.67 5.1-6.53 3.37-1.12 7.25-.1 9.67 2.48 1.21 1.55 1.96 3.16 1.96 5.23v8.36h-16.85Zm3.52-87.66s.3-.7.13-1.05c-.26-7.33 1.64-14.49 8.36-18.03 7.5-3.88 18.09-2.74 24.56 2.61 4.48 4.14 5.53 10.11 5.1 15.81v.65h-38.15Zm.13 175.19c-.03-.76-.06-1.58 0-2.35.52-4.39 3.05-8.48 7.19-10.97 3.28-2.16 7.58-3.4 11.89-3.4 4.57-.09 9.27 1.07 12.8 3.4 4.91 3.54 7.09 9.04 6.14 15.15-.52 4.92-3.84 9.65-8.49 11.63-3.02 1.47-6.74 2.22-10.45 2.22-4.14 0-8.35-.98-11.63-2.87-4.83-2.64-7.26-7.46-7.45-12.8Z"/></svg>`,
  velvia:   `<svg width="100%" height="100%" xmlns="http://www.w3.org/2000/svg" id="film_velvia" version="1.1" viewBox="0 0 800 800"><path d="m381.34 115.97 84.35 39.09 189.28 3.92 128.2-36.84 4.12 52.8-2.75 442.97-.68 64.46L739 729.69 595.29 762.6l-166.63-30.17-47.32-46.63z" style="fill:#73c67f"/><ellipse cx="581.23" cy="105.03" style="fill:#353535" rx="199.89" ry="66.55"/><path d="m375.86 510.94-292.8 3.43-30.17-36.34 2.74-187.2 27.43-37.72 284.28-2.05 14 10.89z" style="fill:#1e1e1e"/><path d="M360.09 141.34H11.06v489.6l364.11 6.17V532.2l-4.8-13.28H92.1l-27.71-21.49-4.65-44.81-.68-169.23 19.19-30.28 71.32-2.05h231.77V141.34z" style="fill:#353535"/><path d="M583.67 771.16c-121.3 0-216.33-45.69-216.33-104.02V644.7H11.54C5.17 644.7 0 639.54 0 633.16V137.7c0-6.37 5.16-11.54 11.54-11.54h355.8v-25.5c0-47.15 108.83-71.82 216.33-71.82S800 53.51 800 100.66v566.47c0 58.33-95.02 104.02-216.33 104.02Zm-193.25-636.3v532.27c0 39.09 77.65 80.95 193.25 80.95s193.25-41.85 193.25-80.95V134.86c-37.62 24.8-115.78 37.62-193.25 37.62s-155.63-12.81-193.25-37.62M23.08 621.62h344.27v-93.36H95.32c-27.63 0-50.11-22.48-50.11-50.11V288.99c0-27.63 22.48-50.11 50.11-50.11h272.03v-89.65H23.08v472.38Zm72.24-359.67c-14.9 0-27.03 12.12-27.03 27.03v189.16c0 14.91 12.13 27.03 27.03 27.03h272.03V261.95zM583.67 51.92c-117.97 0-193.25 28.87-193.25 48.74s75.28 48.74 193.25 48.74 193.25-28.87 193.25-48.74-75.28-48.74-193.25-48.74M422.39 657.08c-6.37 0-11.54-5.16-11.54-11.54V183.12c0-6.37 5.16-11.54 11.54-11.54s11.54 5.16 11.54 11.54v462.43c0 6.37-5.17 11.54-11.54 11.54Zm-84.83-47.69h-50.78c-6.37 0-11.54-5.16-11.54-11.54v-44.59c0-6.37 5.16-11.54 11.54-11.54h50.78c6.37 0 11.54 5.16 11.54 11.54v44.59c0 6.37-5.16 11.54-11.54 11.54m-39.25-23.08h27.71V564.8h-27.71zm-77.71 23.08h-50.78c-6.37 0-11.54-5.16-11.54-11.54v-44.59c0-6.37 5.16-11.54 11.54-11.54h50.78c6.37 0 11.54 5.16 11.54 11.54v44.59c0 6.37-5.16 11.54-11.54 11.54m-39.25-23.08h27.71V564.8h-27.71zm-77.71 23.08H52.86c-6.37 0-11.54-5.16-11.54-11.54v-44.59c0-6.37 5.16-11.54 11.54-11.54h50.78c6.37 0 11.54 5.16 11.54 11.54v44.59c0 6.37-5.16 11.54-11.54 11.54m-39.25-23.08H92.1V564.8H64.39zm273.17-359.66h-50.78c-6.37 0-11.54-5.16-11.54-11.54v-44.59c0-6.37 5.16-11.54 11.54-11.54h50.78c6.37 0 11.54 5.16 11.54 11.54v44.59c0 6.37-5.16 11.54-11.54 11.54m-39.25-23.08h27.71v-21.51h-27.71zm-77.71 23.08h-50.78c-6.37 0-11.54-5.16-11.54-11.54v-44.59c0-6.37 5.16-11.54 11.54-11.54h50.78c6.37 0 11.54 5.16 11.54 11.54v44.59c0 6.37-5.16 11.54-11.54 11.54m-39.25-23.08h27.71v-21.51h-27.71zm-77.71 23.08H52.86c-6.37 0-11.54-5.16-11.54-11.54v-44.59c0-6.37 5.16-11.54 11.54-11.54h50.78c6.37 0 11.54 5.16 11.54 11.54v44.59c0 6.37-5.16 11.54-11.54 11.54m-39.25-23.08H92.1v-21.51H64.39zm519.28-70.85c-23.47 0-100.05-2.31-100.05-32.06S560.2 68.6 583.67 68.6s100.05 2.31 100.05 32.06-76.58 32.06-100.05 32.06m-71.3-32.06c11.44 4.16 36.01 8.98 71.3 8.98s59.87-4.82 71.3-8.98c-11.44-4.16-36.01-8.98-71.3-8.98s-59.87 4.82-71.3 8.98"/><path d="m455.08 504.3 175.71-209.8 7.81-9.31-5.48 241.94-78.37 93.76-99.66-.02z" style="fill:#fff"/><path d="M519.1 576.61v-10.73h17.96c1.11 0 2.23-.07 3.33-.22a7.77 7.77 0 0 0 5.13-2.99 7.8 7.8 0 0 0 1.51-3.65c.12-.87.19-1.74.22-2.62.17-5.93.17-11.86 0-17.78-.03-.87-.1-1.75-.22-2.62a7.74 7.74 0 0 0-2.99-5.13 7.66 7.66 0 0 0-3.65-1.51c-1.1-.15-2.22-.23-3.33-.23h-29.93v13.2h25.62c.45 0 .9.04 1.34.13a2.834 2.834 0 0 1 2.27 2.49c.17 1.7.17 3.41 0 5.11a2.823 2.823 0 0 1-2.27 2.49c-.44.09-.89.13-1.34.13h-25.62v23.94h-7.65V483.3l-20.39 24.31v80.48c0 1.03.09 2.05.26 3.07a7.49 7.49 0 0 0 6.14 6.14c1.01.17 2.04.26 3.07.26h58.81v-20.93h-28.26Z" style="fill:#e53517"/><path d="M507.13 521.63h30.28c1.62 0 3.24.1 4.85.29 2.5.31 4.87 1.29 6.86 2.84 2.89 2.26 4.77 5.58 5.21 9.23q.3 2.415.3 4.86v50.03l12.43-14.82v-38.69c0-2.91-.34-5.8-1-8.63a23.21 23.21 0 0 0-17.31-17.32c-2.83-.66-5.73-1-8.63-1h-32.97v13.21ZM507.14 501.08v-13.2h40.23v13.2z" style="fill:#e53517"/><path d="M574.32 480.55v84.87l19.77-23.56V470.5c0-1.32-.11-2.63-.34-3.94a7.49 7.49 0 0 0-5.52-5.97c-.44-.11-.88-.21-1.33-.28q-1.83-.3-3.69-.3h-64.17l-17.24 20.54z" style="fill:#e53517"/><path d="M455.08 262.06V504.3l178.04-212.58v235.41l-78.37 93.76h187.24V262.14z" style="fill:#05a45c"/><path d="M712.69 597.98h-42.73c-3.95 0-7.66.07-7.66-6.83v-27.98h7.57v19.68h13.18v-18.66h7.7v18.66h21.94zM662.3 462.59v-14.64h50.39v14.64zM697.26 510.57h-3.37v-14.08h7.21c1.72 0 5.65.1 5.72-4.83.06-3.98-1.54-5.29-5.41-5.3H662.3v-14.65h33.38c6.39 0 12.14.91 15.93 6.84 4.18 6.53 3.11 20.42.03 25.47-3.98 6.51-9.56 6.54-14.38 6.54ZM712.69 342.98v22.72c0 5.27-.16 8.54-6.88 8.53H662.3v-14.62h42.87v-16.62h7.52ZM712.69 339.11H662.3v-16.29l33.08-8.68-33.08-8.83v-20.12h50.39v14.2l-35.67-.02 35.67 9.6v12.23l-35.41 9.84h35.41zM662.3 558.34v-14.42h37.79c3.25 0 4.73-.52 5.62-2.07 1.5-2.59 1.5-7.66.04-10.26-.81-1.44-1.94-2.24-5.43-2.25-3.88-.01-38.03 0-38.03 0v-14.37h33c2.5 0 8.12-.09 11.34 1.84 2.62 1.57 5.09 4.15 6.38 8.76 1.77 6.32 1.73 15.93-.04 21.82-1.92 6.38-5.72 10.94-13.97 10.96-8.25.01-36.71 0-36.71 0ZM712.69 438.44h-42.73c-3.95 0-7.66.07-7.66-6.83v-27.98h7.57v19.68h13.18v-18.66h7.7v18.66h21.94zM662.3 398.4v-14.64h50.39v14.64z" style="fill:#fff"/><path d="M419.16 298.01h358.78v286.93H419.16z" style="fill:none;stroke:#000;stroke-width:.5px" transform="rotate(-90 598.545 441.475)"/></svg>`,
  faded:    `<svg width="100%" height="100%" xmlns="http://www.w3.org/2000/svg" id="film_faded" version="1.1" viewBox="0 0 800 800"><path d="m381.34 115.97 84.35 39.09 189.28 3.92 128.2-36.84 4.12 52.8-2.75 442.97-.68 64.46L739 729.69 595.29 762.6l-166.63-30.17-47.32-46.63z" style="fill:#fff"/><ellipse cx="581.23" cy="105.03" style="fill:#353535" rx="199.89" ry="66.55"/><path d="m375.86 510.94-292.8 3.43-30.17-36.34 2.74-187.2 27.43-37.72 284.28-2.05 14 10.89z" style="fill:#1e1e1e"/><path d="M360.09 141.34H11.06v489.6l364.11 6.17V532.2l-4.8-13.28H92.1l-27.71-21.49-4.65-44.81-.68-169.23 19.19-30.28 71.32-2.05h231.77V141.34z" style="fill:#353535"/><path d="M583.67 771.16c-121.3 0-216.33-45.69-216.33-104.02V644.7H11.54C5.17 644.7 0 639.54 0 633.16V137.7c0-6.37 5.16-11.54 11.54-11.54h355.8v-25.5c0-47.15 108.83-71.82 216.33-71.82S800 53.51 800 100.66v566.47c0 58.33-95.02 104.02-216.33 104.02Zm-193.25-636.3v532.27c0 39.09 77.65 80.95 193.25 80.95s193.25-41.85 193.25-80.95V134.86c-37.62 24.8-115.78 37.62-193.25 37.62s-155.63-12.81-193.25-37.62M23.08 621.62h344.27v-93.36H95.32c-27.63 0-50.11-22.48-50.11-50.11V288.99c0-27.63 22.48-50.11 50.11-50.11h272.03v-89.65H23.08v472.38Zm72.24-359.67c-14.9 0-27.03 12.12-27.03 27.03v189.16c0 14.91 12.13 27.03 27.03 27.03h272.03V261.95zM583.67 51.92c-117.97 0-193.25 28.87-193.25 48.74s75.28 48.74 193.25 48.74 193.25-28.87 193.25-48.74-75.28-48.74-193.25-48.74M422.39 657.08c-6.37 0-11.54-5.16-11.54-11.54V183.12c0-6.37 5.16-11.54 11.54-11.54s11.54 5.16 11.54 11.54v462.43c0 6.37-5.17 11.54-11.54 11.54Zm-84.83-47.69h-50.78c-6.37 0-11.54-5.16-11.54-11.54v-44.59c0-6.37 5.16-11.54 11.54-11.54h50.78c6.37 0 11.54 5.16 11.54 11.54v44.59c0 6.37-5.16 11.54-11.54 11.54m-39.25-23.08h27.71V564.8h-27.71zm-77.71 23.08h-50.78c-6.37 0-11.54-5.16-11.54-11.54v-44.59c0-6.37 5.16-11.54 11.54-11.54h50.78c6.37 0 11.54 5.16 11.54 11.54v44.59c0 6.37-5.16 11.54-11.54 11.54m-39.25-23.08h27.71V564.8h-27.71zm-77.71 23.08H52.86c-6.37 0-11.54-5.16-11.54-11.54v-44.59c0-6.37 5.16-11.54 11.54-11.54h50.78c6.37 0 11.54 5.16 11.54 11.54v44.59c0 6.37-5.16 11.54-11.54 11.54m-39.25-23.08H92.1V564.8H64.39zm273.17-359.66h-50.78c-6.37 0-11.54-5.16-11.54-11.54v-44.59c0-6.37 5.16-11.54 11.54-11.54h50.78c6.37 0 11.54 5.16 11.54 11.54v44.59c0 6.37-5.16 11.54-11.54 11.54m-39.25-23.08h27.71v-21.51h-27.71zm-77.71 23.08h-50.78c-6.37 0-11.54-5.16-11.54-11.54v-44.59c0-6.37 5.16-11.54 11.54-11.54h50.78c6.37 0 11.54 5.16 11.54 11.54v44.59c0 6.37-5.16 11.54-11.54 11.54m-39.25-23.08h27.71v-21.51h-27.71zm-77.71 23.08H52.86c-6.37 0-11.54-5.16-11.54-11.54v-44.59c0-6.37 5.16-11.54 11.54-11.54h50.78c6.37 0 11.54 5.16 11.54 11.54v44.59c0 6.37-5.16 11.54-11.54 11.54m-39.25-23.08H92.1v-21.51H64.39zm519.28-70.85c-23.47 0-100.05-2.31-100.05-32.06S560.2 68.6 583.67 68.6s100.05 2.31 100.05 32.06-76.58 32.06-100.05 32.06m-71.3-32.06c11.44 4.16 36.01 8.98 71.3 8.98s59.87-4.82 71.3-8.98c-11.44-4.16-36.01-8.98-71.3-8.98s-59.87 4.82-71.3 8.98"/><g id="text2995"><path id="path3000" d="m557.66 670.05.36-90.68h81.24v23.56h-63.8v43.39h36.49c9.28 0 14.92 2.45 18.69 5.06 3.72 2.61 5.66 5.62 6.83 8.79s1.89 7.11 1.89 14.13c0 4.16.05 8-.23 16.49l-18.65-.26q0-.84.15-4.38c.15-2.73.23-4.84.23-6.33 0-3.8-.62-7.48-2.6-8.56-1.94-.81-4.92-1.21-13.64-1.21h-46.97" style="fill:#0091ca"/><path id="path3002" d="M597.49 567.34c-7.14 0-14.05-2.2-20.73-6.59s-11.78-10.6-15.3-18.62c-3.52-8.08-5.28-17.09-5.28-27.02 0-15.34 4-27.91 12.01-37.71 7.96-9.8 18.03-14.7 30.22-14.7 12.29 0 22.49 4.96 30.6 14.89 8.06 9.86 12.09 22.31 12.09 37.33 0 9.29-1.68 18.17-5.05 26.64-3.37 8.4-8.65 14.8-15.12 19.19-6.53 4.39-14.1 6.59-23.43 6.59m1.14-24.25c8.06 0 15.31-3.11 19.59-7.88s8.23-13.19 8.23-20.19-3.24-15.19-7.51-19.91c-4.3-4.76-12.31-7.88-20.47-7.88-7.96 0-16.24 2.57-20.52 7.34-4.28 4.71-8.23 13.45-8.23 20.45s4.49 15.41 8.77 20.19c4.28 4.77 12.08 7.88 20.14 7.88" style="fill:#0091ca"/><path id="path3004" d="M558.02 449.58v-34.41l64.69-24.59-64.69-24.78v-33.95h81.24v23.89h-62.15l62.15 24.13v22.36l-62.15 23.01h62.15v24.34z" style="fill:#0091ca"/><path id="path3008" d="M597.49 320.63c-7.14 0-14.05-2.2-20.73-6.59s-11.78-10.6-15.3-18.62c-3.52-8.08-5.28-17.09-5.28-27.02 0-15.34 4-27.91 12.01-37.71 7.96-9.8 18.03-14.7 30.22-14.7 12.29 0 22.49 4.96 30.6 14.89 8.06 9.86 12.09 22.31 12.09 37.33 0 9.29-1.68 18.17-5.05 26.64-3.37 8.4-8.65 14.8-15.12 19.19-6.53 4.39-14.1 6.59-23.43 6.59m1.14-24.25c8.06 0 15.31-3.11 19.59-7.88s8.23-13.19 8.23-20.19-3.24-15.19-7.51-19.91c-4.3-4.76-12.31-7.88-20.47-7.88-7.96 0-16.24 2.57-20.52 7.34-4.28 4.71-8.23 13.45-8.23 20.45s4.49 15.41 8.77 20.19c4.28 4.77 12.08 7.88 20.14 7.88" style="fill:#0091ca"/></g></svg>`,
  cyano:    `<svg width="100%" height="100%" xmlns="http://www.w3.org/2000/svg" id="film_cyano" version="1.1" viewBox="0 0 800 800"><path d="m381.34 115.97 84.35 39.09 189.28 3.92 128.2-36.84 4.12 52.8-2.75 442.97-.68 64.46L739 729.69 595.29 762.6l-166.63-30.17-47.32-46.63z" style="fill:#3a4eaf"/><ellipse cx="581.23" cy="105.03" style="fill:#353535" rx="199.89" ry="66.55"/><path d="m375.86 510.94-292.8 3.43-30.17-36.34 2.74-187.2 27.43-37.72 284.28-2.05 14 10.89z" style="fill:#1e1e1e"/><path d="M360.09 141.34H11.06v489.6l364.11 6.17V532.2l-4.8-13.28H92.1l-27.71-21.49-4.65-44.81-.68-169.23 19.19-30.28 71.32-2.05h231.77V141.34z" style="fill:#353535"/><path d="M583.67 771.16c-121.3 0-216.33-45.69-216.33-104.02V644.7H11.54C5.17 644.7 0 639.54 0 633.16V137.7c0-6.37 5.16-11.54 11.54-11.54h355.8v-25.5c0-47.15 108.83-71.82 216.33-71.82S800 53.51 800 100.66v566.47c0 58.33-95.02 104.02-216.33 104.02Zm-193.25-636.3v532.27c0 39.09 77.65 80.95 193.25 80.95s193.25-41.85 193.25-80.95V134.86c-37.62 24.8-115.78 37.62-193.25 37.62s-155.63-12.81-193.25-37.62M23.08 621.62h344.27v-93.36H95.32c-27.63 0-50.11-22.48-50.11-50.11V288.99c0-27.63 22.48-50.11 50.11-50.11h272.03v-89.65H23.08v472.38Zm72.24-359.67c-14.9 0-27.03 12.12-27.03 27.03v189.16c0 14.91 12.13 27.03 27.03 27.03h272.03V261.95zM583.67 51.92c-117.97 0-193.25 28.87-193.25 48.74s75.28 48.74 193.25 48.74 193.25-28.87 193.25-48.74-75.28-48.74-193.25-48.74M422.39 657.08c-6.37 0-11.54-5.16-11.54-11.54V183.12c0-6.37 5.16-11.54 11.54-11.54s11.54 5.16 11.54 11.54v462.43c0 6.37-5.17 11.54-11.54 11.54Zm-84.83-47.69h-50.78c-6.37 0-11.54-5.16-11.54-11.54v-44.59c0-6.37 5.16-11.54 11.54-11.54h50.78c6.37 0 11.54 5.16 11.54 11.54v44.59c0 6.37-5.16 11.54-11.54 11.54m-39.25-23.08h27.71V564.8h-27.71zm-77.71 23.08h-50.78c-6.37 0-11.54-5.16-11.54-11.54v-44.59c0-6.37 5.16-11.54 11.54-11.54h50.78c6.37 0 11.54 5.16 11.54 11.54v44.59c0 6.37-5.16 11.54-11.54 11.54m-39.25-23.08h27.71V564.8h-27.71zm-77.71 23.08H52.86c-6.37 0-11.54-5.16-11.54-11.54v-44.59c0-6.37 5.16-11.54 11.54-11.54h50.78c6.37 0 11.54 5.16 11.54 11.54v44.59c0 6.37-5.16 11.54-11.54 11.54m-39.25-23.08H92.1V564.8H64.39zm273.17-359.66h-50.78c-6.37 0-11.54-5.16-11.54-11.54v-44.59c0-6.37 5.16-11.54 11.54-11.54h50.78c6.37 0 11.54 5.16 11.54 11.54v44.59c0 6.37-5.16 11.54-11.54 11.54m-39.25-23.08h27.71v-21.51h-27.71zm-77.71 23.08h-50.78c-6.37 0-11.54-5.16-11.54-11.54v-44.59c0-6.37 5.16-11.54 11.54-11.54h50.78c6.37 0 11.54 5.16 11.54 11.54v44.59c0 6.37-5.16 11.54-11.54 11.54m-39.25-23.08h27.71v-21.51h-27.71zm-77.71 23.08H52.86c-6.37 0-11.54-5.16-11.54-11.54v-44.59c0-6.37 5.16-11.54 11.54-11.54h50.78c6.37 0 11.54 5.16 11.54 11.54v44.59c0 6.37-5.16 11.54-11.54 11.54m-39.25-23.08H92.1v-21.51H64.39zm519.28-70.85c-23.47 0-100.05-2.31-100.05-32.06S560.2 68.6 583.67 68.6s100.05 2.31 100.05 32.06-76.58 32.06-100.05 32.06m-71.3-32.06c11.44 4.16 36.01 8.98 71.3 8.98s59.87-4.82 71.3-8.98c-11.44-4.16-36.01-8.98-71.3-8.98s-59.87 4.82-71.3 8.98"/></svg>`,
  redscale: `<svg width="100%" height="100%" xmlns="http://www.w3.org/2000/svg" id="film_redscale" version="1.1" viewBox="0 0 800 800"><path d="m381.34 115.97 84.35 39.09 189.28 3.92 128.2-36.84 4.12 52.8-2.75 442.97-.68 64.46L739 729.69 595.29 762.6l-166.63-30.17-47.32-46.63z" style="fill:#ed3535"/><ellipse cx="581.23" cy="105.03" style="fill:#353535" rx="199.89" ry="66.55"/><path d="m375.86 510.94-292.8 3.43-30.17-36.34 2.74-187.2 27.43-37.72 284.28-2.05 14 10.89z" style="fill:#1e1e1e"/><path d="M360.09 141.34H11.06v489.6l364.11 6.17V532.2l-4.8-13.28H92.1l-27.71-21.49-4.65-44.81-.68-169.23 19.19-30.28 71.32-2.05h231.77V141.34z" style="fill:#353535"/><path d="M583.67 771.16c-121.3 0-216.33-45.69-216.33-104.02V644.7H11.54C5.17 644.7 0 639.54 0 633.16V137.7c0-6.37 5.16-11.54 11.54-11.54h355.8v-25.5c0-47.15 108.83-71.82 216.33-71.82S800 53.51 800 100.66v566.47c0 58.33-95.02 104.02-216.33 104.02Zm-193.25-636.3v532.27c0 39.09 77.65 80.95 193.25 80.95s193.25-41.85 193.25-80.95V134.86c-37.62 24.8-115.78 37.62-193.25 37.62s-155.63-12.81-193.25-37.62M23.08 621.62h344.27v-93.36H95.32c-27.63 0-50.11-22.48-50.11-50.11V288.99c0-27.63 22.48-50.11 50.11-50.11h272.03v-89.65H23.08v472.38Zm72.24-359.67c-14.9 0-27.03 12.12-27.03 27.03v189.16c0 14.91 12.13 27.03 27.03 27.03h272.03V261.95zM583.67 51.92c-117.97 0-193.25 28.87-193.25 48.74s75.28 48.74 193.25 48.74 193.25-28.87 193.25-48.74-75.28-48.74-193.25-48.74M422.39 657.08c-6.37 0-11.54-5.16-11.54-11.54V183.12c0-6.37 5.16-11.54 11.54-11.54s11.54 5.16 11.54 11.54v462.43c0 6.37-5.17 11.54-11.54 11.54Zm-84.83-47.69h-50.78c-6.37 0-11.54-5.16-11.54-11.54v-44.59c0-6.37 5.16-11.54 11.54-11.54h50.78c6.37 0 11.54 5.16 11.54 11.54v44.59c0 6.37-5.16 11.54-11.54 11.54m-39.25-23.08h27.71V564.8h-27.71zm-77.71 23.08h-50.78c-6.37 0-11.54-5.16-11.54-11.54v-44.59c0-6.37 5.16-11.54 11.54-11.54h50.78c6.37 0 11.54 5.16 11.54 11.54v44.59c0 6.37-5.16 11.54-11.54 11.54m-39.25-23.08h27.71V564.8h-27.71zm-77.71 23.08H52.86c-6.37 0-11.54-5.16-11.54-11.54v-44.59c0-6.37 5.16-11.54 11.54-11.54h50.78c6.37 0 11.54 5.16 11.54 11.54v44.59c0 6.37-5.16 11.54-11.54 11.54m-39.25-23.08H92.1V564.8H64.39zm273.17-359.66h-50.78c-6.37 0-11.54-5.16-11.54-11.54v-44.59c0-6.37 5.16-11.54 11.54-11.54h50.78c6.37 0 11.54 5.16 11.54 11.54v44.59c0 6.37-5.16 11.54-11.54 11.54m-39.25-23.08h27.71v-21.51h-27.71zm-77.71 23.08h-50.78c-6.37 0-11.54-5.16-11.54-11.54v-44.59c0-6.37 5.16-11.54 11.54-11.54h50.78c6.37 0 11.54 5.16 11.54 11.54v44.59c0 6.37-5.16 11.54-11.54 11.54m-39.25-23.08h27.71v-21.51h-27.71zm-77.71 23.08H52.86c-6.37 0-11.54-5.16-11.54-11.54v-44.59c0-6.37 5.16-11.54 11.54-11.54h50.78c6.37 0 11.54 5.16 11.54 11.54v44.59c0 6.37-5.16 11.54-11.54 11.54m-39.25-23.08H92.1v-21.51H64.39zm519.28-70.85c-23.47 0-100.05-2.31-100.05-32.06S560.2 68.6 583.67 68.6s100.05 2.31 100.05 32.06-76.58 32.06-100.05 32.06m-71.3-32.06c11.44 4.16 36.01 8.98 71.3 8.98s59.87-4.82 71.3-8.98c-11.44-4.16-36.01-8.98-71.3-8.98s-59.87 4.82-71.3 8.98"/></svg>`,
  xpro:     `<svg width="100%" height="100%" xmlns="http://www.w3.org/2000/svg" id="film_xpro" version="1.1" viewBox="0 0 800 800"><path d="m381.34 115.97 84.35 39.09 189.28 3.92 128.2-36.84 4.12 52.8-2.75 442.97-.68 64.46L739 729.69 595.29 762.6l-166.63-30.17-47.32-46.63z" style="fill:#e9f91e"/><ellipse cx="581.23" cy="105.03" style="fill:#353535" rx="199.89" ry="66.55"/><path d="m375.86 510.94-292.8 3.43-30.17-36.34 2.74-187.2 27.43-37.72 284.28-2.05 14 10.89z" style="fill:#1e1e1e"/><path d="M360.09 141.34H11.06v489.6l364.11 6.17V532.2l-4.8-13.28H92.1l-27.71-21.49-4.65-44.81-.68-169.23 19.19-30.28 71.32-2.05h231.77V141.34z" style="fill:#353535"/><path d="M583.67 771.16c-121.3 0-216.33-45.69-216.33-104.02V644.7H11.54C5.17 644.7 0 639.54 0 633.16V137.7c0-6.37 5.16-11.54 11.54-11.54h355.8v-25.5c0-47.15 108.83-71.82 216.33-71.82S800 53.51 800 100.66v566.47c0 58.33-95.02 104.02-216.33 104.02Zm-193.25-636.3v532.27c0 39.09 77.65 80.95 193.25 80.95s193.25-41.85 193.25-80.95V134.86c-37.62 24.8-115.78 37.62-193.25 37.62s-155.63-12.81-193.25-37.62M23.08 621.62h344.27v-93.36H95.32c-27.63 0-50.11-22.48-50.11-50.11V288.99c0-27.63 22.48-50.11 50.11-50.11h272.03v-89.65H23.08v472.38Zm72.24-359.67c-14.9 0-27.03 12.12-27.03 27.03v189.16c0 14.91 12.13 27.03 27.03 27.03h272.03V261.95zM583.67 51.92c-117.97 0-193.25 28.87-193.25 48.74s75.28 48.74 193.25 48.74 193.25-28.87 193.25-48.74-75.28-48.74-193.25-48.74M422.39 657.08c-6.37 0-11.54-5.16-11.54-11.54V183.12c0-6.37 5.16-11.54 11.54-11.54s11.54 5.16 11.54 11.54v462.43c0 6.37-5.17 11.54-11.54 11.54Zm-84.83-47.69h-50.78c-6.37 0-11.54-5.16-11.54-11.54v-44.59c0-6.37 5.16-11.54 11.54-11.54h50.78c6.37 0 11.54 5.16 11.54 11.54v44.59c0 6.37-5.16 11.54-11.54 11.54m-39.25-23.08h27.71V564.8h-27.71zm-77.71 23.08h-50.78c-6.37 0-11.54-5.16-11.54-11.54v-44.59c0-6.37 5.16-11.54 11.54-11.54h50.78c6.37 0 11.54 5.16 11.54 11.54v44.59c0 6.37-5.16 11.54-11.54 11.54m-39.25-23.08h27.71V564.8h-27.71zm-77.71 23.08H52.86c-6.37 0-11.54-5.16-11.54-11.54v-44.59c0-6.37 5.16-11.54 11.54-11.54h50.78c6.37 0 11.54 5.16 11.54 11.54v44.59c0 6.37-5.16 11.54-11.54 11.54m-39.25-23.08H92.1V564.8H64.39zm273.17-359.66h-50.78c-6.37 0-11.54-5.16-11.54-11.54v-44.59c0-6.37 5.16-11.54 11.54-11.54h50.78c6.37 0 11.54 5.16 11.54 11.54v44.59c0 6.37-5.16 11.54-11.54 11.54m-39.25-23.08h27.71v-21.51h-27.71zm-77.71 23.08h-50.78c-6.37 0-11.54-5.16-11.54-11.54v-44.59c0-6.37 5.16-11.54 11.54-11.54h50.78c6.37 0 11.54 5.16 11.54 11.54v44.59c0 6.37-5.16 11.54-11.54 11.54m-39.25-23.08h27.71v-21.51h-27.71zm-77.71 23.08H52.86c-6.37 0-11.54-5.16-11.54-11.54v-44.59c0-6.37 5.16-11.54 11.54-11.54h50.78c6.37 0 11.54 5.16 11.54 11.54v44.59c0 6.37-5.16 11.54-11.54 11.54m-39.25-23.08H92.1v-21.51H64.39zm519.28-70.85c-23.47 0-100.05-2.31-100.05-32.06S560.2 68.6 583.67 68.6s100.05 2.31 100.05 32.06-76.58 32.06-100.05 32.06m-71.3-32.06c11.44 4.16 36.01 8.98 71.3 8.98s59.87-4.82 71.3-8.98c-11.44-4.16-36.01-8.98-71.3-8.98s-59.87 4.82-71.3 8.98"/><path d="M547.69 684.29v-433.9h81.41v433.9z" style="fill:#e2091a"/><path d="M563.87 667.61v-14.04h42.2v14.04h-42.2z" style="fill:#fff;stroke-miterlimit:3.86;stroke:#fff"/><path d="M584.93 632.52v-7.1h14.09v7.1zm-7.04 13.97v-35.05h28.19v35.05z" style="fill:#fff;fill-rule:evenodd"/><path d="M584.93 632.52v-7.1h14.09v7.1zm-7.04 13.97v-35.05h28.19v35.05z" style="stroke-miterlimit:3.86;fill:none;stroke:#fff"/><path d="M584.93 526.9v-7.1h14.09v7.1zm-7.04 13.98v-35.05h28.19v35.05z" style="fill:#fff;fill-rule:evenodd"/><path d="M584.93 526.9v-7.1h14.09v7.1zm-7.04 13.98v-35.05h28.19v35.05z" style="stroke-miterlimit:3.86;fill:none;stroke:#fff"/><path d="M577.89 386.09v-35.05h28.19v21.08h7.03v13.97zm7.04-13.98v-7.1h14.09v7.1z" style="fill:#fff;fill-rule:evenodd"/><path d="M577.89 386.09v-35.05h28.19v21.08h7.03v13.97zm7.04-13.98v-7.1h14.09v7.1z" style="stroke-miterlimit:3.86;fill:none;stroke:#fff"/><path d="M577.89 604.36v-49.27h7.07v-7.05h21.11v14.09H585v7.04h21.07v14.07H585v7.04h21.07v14.08h-28.18z" style="fill:#fff;stroke-miterlimit:3.86;stroke:#fff"/><path d="M577.89 498.77v-35.18h28.19v7h7.03v28.23h-7.03V477.7H599v21.12zm7.08-14.08v-7.08h7.02v7.08z" style="fill:#fff;fill-rule:evenodd"/><path d="M577.89 498.77v-35.18h28.19v7h7.03v28.23h-7.03V477.7H599v21.12l-21.11-.05Zm7.08-14.08v-7.08h7.02v7.08z" style="stroke-miterlimit:3.86;fill:none;stroke:#fff"/><path d="M577.89 456.56h28.18v-14.1h-21.11v-7.05h-7.07v21.15z" style="fill:#fff;stroke-miterlimit:3.86;stroke:#fff"/><path d="M584.93 414.34h14.09v-7.1h-14.09zm-7.04 7.02v-28.09h28.19v28.09h-7.03v6.96h-14.08v-6.96z" style="fill:#fff;fill-rule:evenodd"/><path d="M584.93 414.34h14.09v-7.1h-14.09v7.1Zm-7.04 7.02v-28.09h28.19v28.09h-7.03v6.96h-14.08v-6.96z" style="stroke-miterlimit:3.86;fill:none;stroke:#fff"/><path d="M577.89 308.74h28.18v14.07h-21.15v7.06h21.15v14.14h-42.23v-14.14h14.05v-21.13zM577.89 301.72v-14.06h14.09v-6.99h-14.09v-14.18h28.18v14.14h6.95v20.91h-6.95v-13.78h-6.98v13.82l-21.2.14z" style="fill:#fff;stroke-miterlimit:3.86;stroke:#fff"/><path d="M629.1 684.29v-433.9l19.96-15.24v427.34l-19.96 21.8z" style="fill:#cb0f16;stroke:#cb0f16;stroke-miterlimit:3.86"/><path d="m629.1 250.39 19.96-15.24h-81.19l-20.18 15.24z" style="fill:#e83336"/></svg>`
};

let selectedFilm = null;
let activeFilm   = null;
let rollDeveloped = false;
let framesTaken  = 0;
let lastFilename = null;
let latestSeq    = 0;
let currentGalleryDir = null;
let galleryPhotos = [];
let lightboxIndex = 0;
let currentLightboxIsPreview = false;
let appMode      = 'analog';
let cfg = { mode:'analog', flash:true, delayMs:500, res:'uxga', gain:'64x', sd:true, ssid:'Charm-Cam', password:'camera123' };
let draftCfg = { ...cfg };
let isCapturing = false;
let statusPollTimer = null;
let sheetTargetDir = null;
let renameTargetDir = null;

function filmCanisterSvg(id){ return FILM_SVGS[id] || FILM_SVGS.natural; }

document.addEventListener('DOMContentLoaded', () => {
  initSprockets();
  renderRolls();
  Promise.all([
    fetch('/settings', {cache:'no-store'}).then(r=>r.json()).catch(()=>cfg),
    fetch('/status',   {cache:'no-store'}).then(r=>r.json()).catch(()=>({film:'',frames:0,developed:false,mode:'analog',sd:true}))
  ]).then(([settings, st]) => {
    cfg = { ...cfg, ...settings };
    draftCfg = { ...cfg };
    appMode = cfg.mode || st.mode || 'analog';
    rollDeveloped = !!st.developed;
    latestSeq = st.seq || 0;
    lastFilename = st.lastFile || null;
    updateHeaderState(st.sd !== false);
    syncQuickControls();
    renderLoadScreen();

    if (appMode === 'digital') {
      activeFilm = FILMS[0];
      framesTaken = st.frames || 0;
      startDigitalShoot(false);
    } else if (st.film && !st.developed) {
      activeFilm = FILMS.find(f => f.id === st.film) || FILMS[0];
      framesTaken = st.frames || 0;
      const p = activeFilm.sensor;
      fetch('/filter?brightness=' + p.brightness + '&saturation=' + p.saturation + '&contrast=' + p.contrast + '&effect=' + p.effect).catch(()=>{});
      resumeShoot();
      if (framesTaken > 0) loadLatestPreview(true);
    } else if (st.film && st.developed && st.lastDir) {
      activeFilm = FILMS.find(f => f.id === st.film) || null;
      viewArchiveRoll(st.lastDir, st.film);
    } else {
      showScreen('screen-load');
    }
  });
});

function initSprockets() {
  const holes = Array(16).fill('<span></span>').join('');
  document.getElementById('sprockets-top').innerHTML = holes;
  document.getElementById('sprockets-bot').innerHTML = holes;
}

function updateHeaderState(sdOk) {
  document.getElementById('mode-tag').textContent = appMode === 'digital' ? 'Digital' : 'Analog';
  const dot = document.getElementById('status-dot');
  const txt = document.getElementById('status-text');
  dot.className = sdOk ? 'sd-dot' : 'sd-dot err';
  txt.textContent = sdOk ? 'SD Ready' : 'No SD';
}

function showScreen(id) {
  document.querySelectorAll('.screen').forEach(s => s.classList.remove('active'));
  document.getElementById(id).classList.add('active');
  document.querySelectorAll('.nav-btn').forEach(b => b.classList.remove('active'));
  if (id === 'screen-shoot' || id === 'screen-load') document.getElementById('nav-shoot').classList.add('active');
  else if (id === 'screen-archive' || id === 'screen-gallery') document.getElementById('nav-rolls').classList.add('active');
  else if (id === 'screen-settings') document.getElementById('nav-settings').classList.add('active');

  if (id === 'screen-shoot') startStatusPoll();
  else stopStatusPoll();
}

function goShootTab() {
  if (appMode === 'digital') { showScreen('screen-shoot'); return; }
  if (activeFilm && !rollDeveloped) showScreen('screen-shoot');
  else goToLoadScreen();
}

function goToLoadScreen() {
  if (appMode === 'digital') { showScreen('screen-shoot'); return; }
  selectedFilm = null;
  document.querySelectorAll('.film-tile').forEach(c => c.classList.remove('selected'));
  renderLoadScreen();
  showScreen('screen-load');
}

function renderLoadScreen() {
  const resumeBar = document.getElementById('resume-bar');
  const hasActive = (appMode !== 'digital' && activeFilm && !rollDeveloped && framesTaken > 0 && framesTaken <= 36);
  resumeBar.classList.toggle('active', !!hasActive);
  if (hasActive) {
    document.getElementById('resume-msg').textContent = 'Active ' + activeFilm.name + ' roll (' + framesTaken + '/36)';
  }
  const btn = document.getElementById('load-btn');
  if (selectedFilm) {
    btn.disabled = false;
    btn.textContent = 'Load ' + selectedFilm.name + ' roll';
  } else {
    btn.disabled = true;
    btn.textContent = 'Select a film';
  }
}

function renderRolls() {
  const g = document.getElementById('roll-grid');
  g.innerHTML = FILMS.map(f => `<button class="film-tile" onclick="selectRoll('${f.id}')" id="rc-${f.id}">
    <div class="canister-box">${filmCanisterSvg(f.id)}</div>
    <div>
      <div class="film-tile-name">${f.name}</div>
      <div class="film-tile-note">${f.note}</div>
    </div>
  </button>`).join('');
}

function selectRoll(id) {
  selectedFilm = FILMS.find(f => f.id === id);
  document.querySelectorAll('.film-tile').forEach(c => c.classList.remove('selected'));
  document.getElementById('rc-' + id).classList.add('selected');
  renderLoadScreen();
}

async function loadRoll() {
  if (!selectedFilm) return;
  try {
    const r = await fetch('/setroll?film=' + encodeURIComponent(selectedFilm.id));
    const d = await r.json();
    if (!d.ok) { showToast('Could not load roll'); return; }
    rollDeveloped = false;
    activeFilm = selectedFilm;
    framesTaken = 0;
    lastFilename = null;
    latestSeq = 0;
    const p = activeFilm.sensor;
    await fetch('/filter?brightness=' + p.brightness + '&saturation=' + p.saturation + '&contrast=' + p.contrast + '&effect=' + p.effect).catch(()=>{});
    clearViewfinder();
    resumeShoot();
  } catch(e) { showToast('Connection error'); }
}

async function startDigitalShoot(reset) {
  activeFilm = FILMS[0];
  if (reset) framesTaken = 0;
  const p = activeFilm.sensor;
  await fetch('/filter?brightness=' + p.brightness + '&saturation=' + p.saturation + '&contrast=' + p.contrast + '&effect=' + p.effect).catch(()=>{});
  clearViewfinder();
  resumeShoot();
  if (framesTaken > 0) loadLatestPreview(true);
}

function clearViewfinder() {
  const img = document.getElementById('preview-img');
  img.classList.remove('ready');
  img.removeAttribute('src');
  document.getElementById('vf-empty').style.display = 'flex';
  const th = document.getElementById('latest-thumb');
  th.style.display = 'none';
  th.removeAttribute('src');
  document.getElementById('latest-empty').style.display = 'block';
}

function resumeShoot() {
  updateShootUI();
  syncQuickControls();
  showScreen('screen-shoot');
}

function updateShootUI() {
  const isDig = appMode === 'digital';
  document.getElementById('vf-film-pill').textContent = isDig ? 'Digital' : (activeFilm ? activeFilm.name : 'Film');
  document.getElementById('vf-frame-pill').textContent = '#' + String(framesTaken).padStart(2,'0');
  document.getElementById('frames-taken').textContent = String(framesTaken).padStart(2,'0');
  document.getElementById('frames-max').textContent = isDig ? 'shots' : '/36';
  document.getElementById('exp-lbl').textContent = isDig ? 'Saved' : 'Exposed';
  document.getElementById('readout-res').textContent = cfg.res === 'sxga' ? 'SXGA 1280x1024' : 'UXGA 1600x1200';
  document.getElementById('readout-gain').textContent = cfg.gain === '16x' ? 'ISO 16x' : 'ISO 64x';

  const devBtn = document.getElementById('develop-btn');
  if (isDig) {
    devBtn.textContent = 'Open gallery (' + framesTaken + ' shots)';
    devBtn.disabled = false;
  } else {
    devBtn.textContent = 'Develop roll (' + framesTaken + ' shots)';
    devBtn.disabled = (framesTaken === 0);
  }

  const gauge = document.getElementById('film-gauge');
  if (isDig) { gauge.style.display = 'none'; return; }
  gauge.style.display = 'flex';
  const cur = Math.min(36, Math.max(1, framesTaken || 1));
  const start = Math.max(1, Math.min(30, cur - 3));
  let ticks = '';
  for (let n = start; n < start + 7; n++) {
    const cls = (n === framesTaken || (framesTaken === 0 && n === 1))
      ? 'gauge-tick current'
      : (n < framesTaken ? 'gauge-tick exposed' : 'gauge-tick');
    ticks += '<span class="' + cls + '">' + n + '</span>';
  }
  document.getElementById('gauge-nums').innerHTML = ticks;
}

function syncQuickControls() {
  document.getElementById('flash-auto-btn').classList.toggle('active', !!cfg.flash);
  document.getElementById('flash-auto-btn').classList.toggle('tungsten', !!cfg.flash);
  document.getElementById('flash-off-btn').classList.toggle('active', !cfg.flash);
  [0, 500, 2000].forEach(ms => {
    document.getElementById('delay-' + ms + '-btn').classList.toggle('active', cfg.delayMs === ms);
  });
}

async function setFlashQuick(on) {
  cfg.flash = !!on;
  draftCfg.flash = cfg.flash;
  syncQuickControls();
  await postSettingsPatch({ flash: cfg.flash ? '1' : '0' });
}

async function setDelayQuick(ms) {
  cfg.delayMs = ms;
  draftCfg.delayMs = ms;
  syncQuickControls();
  await postSettingsPatch({ delayMs: String(ms) });
}

async function postSettingsPatch(fields) {
  try {
    await fetch('/settings', {
      method: 'POST',
      headers: {'Content-Type': 'application/x-www-form-urlencoded'},
      body: new URLSearchParams(fields)
    });
  } catch(e) {}
}

async function capture() {
  if (isCapturing) return;
  if (appMode !== 'digital' && framesTaken >= 36) {
    showToast('Roll full — develop now');
    return;
  }
  isCapturing = true;
  const btn = document.getElementById('shutter-btn');
  const cd = document.getElementById('vf-countdown');
  const banner = document.getElementById('capture-banner');
  const bannerMsg = document.getElementById('capture-banner-msg');
  const shimmer = document.getElementById('vf-shimmer');
  const nextFrame = framesTaken + 1;

  btn.disabled = true;
  btn.classList.add('firing');
  banner.classList.add('active');
  document.getElementById('sensor-row').style.display = 'none';
  document.getElementById('develop-btn').disabled = true;
  document.getElementById('develop-btn').textContent = 'Capturing frame ' + nextFrame + '...';

  try {
    if (cfg.delayMs > 0) {
      cd.classList.add('active');
      document.getElementById('cd-sub').textContent = 'Capturing frame ' + nextFrame;
      bannerMsg.textContent = 'Stabilizing sensor before exposure ' + nextFrame;
      let leftMs = cfg.delayMs;
      const timerEl = document.getElementById('cd-timer');
      timerEl.textContent = (leftMs / 1000).toFixed(1) + 's';
      await new Promise(resolve => {
        const iv = setInterval(() => {
          leftMs -= 100;
          if (leftMs <= 0) { clearInterval(iv); resolve(); }
          else timerEl.textContent = (leftMs / 1000).toFixed(1) + 's';
        }, 100);
      });
      cd.classList.remove('active');
    }

    bannerMsg.textContent = 'Exposing frame ' + nextFrame + '...';
    const flash = document.getElementById('vf-flash');
    flash.classList.add('active');
    setTimeout(() => flash.classList.remove('active'), 110);

    shimmer.classList.add('active');
    const r = await fetch('/capture?delay=0', { cache: 'no-store' });
    const d = await r.json();
    if (d.ok) {
      framesTaken = d.frames;
      latestSeq = d.seq || (latestSeq + 1);
      lastFilename = d.file || d.path.split('/').pop();
      updateShootUI();
      await loadLatestPreview(true);
      showToast(appMode === 'digital' ? 'Photo saved' : ('Frame ' + String(framesTaken).padStart(2,'0') + ' of 36'));
    } else {
      shimmer.classList.remove('active');
      showToast(d.error === 'full' ? 'Roll full — develop now' : 'Capture failed');
    }
  } catch(e) {
    cd.classList.remove('active');
    shimmer.classList.remove('active');
    showToast('Connection error');
  }

  banner.classList.remove('active');
  document.getElementById('sensor-row').style.display = 'flex';
  btn.classList.remove('firing');
  btn.disabled = false;
  isCapturing = false;
  updateShootUI();
}

function loadLatestPreview(bust) {
  return new Promise(resolve => {
    const img = document.getElementById('preview-img');
    const th = document.getElementById('latest-thumb');
    const shimmer = document.getElementById('vf-shimmer');
    const src = '/latest?seq=' + latestSeq + (bust ? '&t=' + Date.now() : '');
    const tmp = new Image();
    tmp.onload = () => {
      img.src = src;
      img.classList.add('ready');
      document.getElementById('vf-empty').style.display = 'none';
      th.src = src;
      th.style.display = 'block';
      document.getElementById('latest-empty').style.display = 'none';
      shimmer.classList.remove('active');
      resolve();
    };
    tmp.onerror = () => {
      shimmer.classList.remove('active');
      resolve();
    };
    tmp.src = src;
  });
}

function handleVfClick() {
  if (!lastFilename && framesTaken === 0) return;
  openPreviewLightbox();
}

async function goToDevelop() {
  if (appMode === 'digital') {
    try {
      const photos = await fetch('/list', {cache:'no-store'}).then(r=>r.json());
      renderGallery(photos, null);
      showScreen('screen-gallery');
    } catch(e) { showToast('Connection error'); }
    return;
  }
  if (framesTaken === 0) return;
  showScreen('screen-dark');
  try {
    await new Promise(res => setTimeout(res, 1600));
    const r = await fetch('/develop', {cache:'no-store'});
    const d = await r.json();
    if (d.ok) {
      rollDeveloped = true;
      renderGallery(d.photos, d.dir);
      showScreen('screen-gallery');
    } else {
      showToast('Develop failed');
      showScreen('screen-shoot');
    }
  } catch(e) {
    showToast('Connection error');
    showScreen('screen-shoot');
  }
}

async function goToArchive() {
  if (appMode === 'digital') { goToDevelop(); return; }
  showScreen('screen-archive');
  loadArchive();
}

async function loadArchive() {
  try {
    const rolls = await fetch('/rolls', {cache:'no-store'}).then(r=>r.json());
    const list = document.getElementById('archive-list');
    const empty = document.getElementById('archive-empty');
    document.getElementById('archive-sub').textContent = rolls.length + (rolls.length === 1 ? ' developed roll on SD card' : ' developed rolls on SD card');
    if (!rolls.length) {
      list.innerHTML = '';
      empty.style.display = 'block';
      return;
    }
    empty.style.display = 'none';
    list.innerHTML = rolls.map(r => {
      const film = FILMS.find(f => f.id === r.film);
      const title = film ? film.name : r.film;
      return `<div class="roll-row" onclick="viewArchiveRoll('${r.dir}','${r.film}')">
        <div class="roll-row-top">
          <div class="roll-row-left">
            <div class="canister-box" style="width:36px;height:32px">${filmCanisterSvg(r.film)}</div>
            <div style="min-width:0">
              <div class="roll-row-title">${title}</div>
              <div class="roll-row-sub"><span>${r.dir}</span><span>${r.count} frames</span></div>
            </div>
          </div>
          <button class="more-btn" onclick="event.stopPropagation();openRollSheet('${r.dir}','${title}')" aria-label="Roll options">
            <svg width="16" height="16" viewBox="0 0 24 24" fill="currentColor"><circle cx="6" cy="12" r="1.7"/><circle cx="12" cy="12" r="1.7"/><circle cx="18" cy="12" r="1.7"/></svg>
          </button>
        </div>
        <div class="contact-strip" id="strip-${r.dir}">
          <div class="contact-cell"></div><div class="contact-cell"></div><div class="contact-cell"></div><div class="contact-cell"></div>
        </div>
      </div>`;
    }).join('');

    rolls.forEach(async r => {
      try {
        const photos = await fetch('/list?dir=' + encodeURIComponent(r.dir), {cache:'no-store'}).then(x=>x.json());
        const el = document.getElementById('strip-' + r.dir);
        if (!el || !photos.length) return;
        const cells = photos.slice(0, 4).map(p => {
          const name = p.name || p;
          return '<div class="contact-cell"><img src="/photo?name=' + encodeURIComponent(name) + '&dir=' + encodeURIComponent(r.dir) + '" loading="lazy" alt=""></div>';
        });
        while (cells.length < 4) cells.push('<div class="contact-cell"></div>');
        el.innerHTML = cells.join('');
      } catch(e) {}
    });
  } catch(e) { showToast('Connection error'); }
}

async function viewArchiveRoll(dir, filmId) {
  activeFilm = FILMS.find(f => f.id === filmId) || null;
  try {
    const photos = await fetch('/list?dir=' + encodeURIComponent(dir), {cache:'no-store'}).then(r=>r.json());
    renderGallery(photos, dir);
    showScreen('screen-gallery');
  } catch(e) { showToast('Connection error'); }
}

function renderGallery(photos, dir) {
  currentGalleryDir = dir || null;
  galleryPhotos = (photos || []).map(p => p.name || p);
  const title = appMode === 'digital' ? 'Digital gallery' : (activeFilm ? activeFilm.name + ' roll' : 'Developed roll');
  document.getElementById('gallery-title').textContent = title;
  document.getElementById('gallery-sub').textContent = galleryPhotos.length + (appMode === 'digital' ? ' saved photos' : ' exposed frames');
  document.getElementById('gallery-more-btn').style.display = currentGalleryDir ? 'inline-flex' : 'none';

  const g = document.getElementById('gallery-grid');
  if (!galleryPhotos.length) {
    g.innerHTML = '<div class="empty-state" style="grid-column:1/-1">No photos in this roll</div>';
    return;
  }
  const dirParam = currentGalleryDir ? '&dir=' + encodeURIComponent(currentGalleryDir) : '';
  g.innerHTML = galleryPhotos.map((name, i) => `<div class="thumb-card" onclick="openLightboxAt(${i})">
    <img src="/photo?name=${encodeURIComponent(name)}${dirParam}" alt="${name}" loading="lazy">
  </div>`).join('');
}

function openPreviewLightbox() {
  currentLightboxIsPreview = true;
  const img = document.getElementById('lb-img');
  const name = lastFilename || 'LATEST.JPG';
  const url = '/latest?seq=' + latestSeq + '&t=' + Date.now();
  document.getElementById('lb-name').textContent = name.toUpperCase();
  document.getElementById('lb-idx').textContent = 'Frame ' + framesTaken + (appMode === 'digital' ? '' : ' of 36');
  document.getElementById('lb-res').textContent = cfg.res === 'sxga' ? '1280x1024' : '1600x1200';
  document.getElementById('lb-flash').textContent = cfg.flash ? 'Auto flash' : 'Flash off';
  document.getElementById('lb-delay').textContent = cfg.delayMs ? ((cfg.delayMs/1000) + 's delay') : 'No delay';
  img.src = url;
  const dl = document.getElementById('lb-dl');
  dl.href = lastFilename ? ('/photo?name=' + encodeURIComponent(lastFilename) + '&dl=1') : url;
  dl.download = name;
  document.getElementById('lb-delete').style.display = 'none';
  document.getElementById('lb-nav-row').style.display = 'none';
  document.getElementById('lb-strip').style.display = 'none';
  document.getElementById('lightbox').classList.add('open');
}

function openLightboxAt(idx) {
  if (!galleryPhotos.length) return;
  currentLightboxIsPreview = false;
  lightboxIndex = Math.max(0, Math.min(galleryPhotos.length - 1, idx));
  document.getElementById('lb-delete').style.display = 'inline-block';
  document.getElementById('lb-nav-row').style.display = 'flex';
  document.getElementById('lb-strip').style.display = 'flex';
  renderLightboxFrame();
  document.getElementById('lightbox').classList.add('open');
}

function renderLightboxFrame() {
  const name = galleryPhotos[lightboxIndex];
  const dirParam = currentGalleryDir ? '&dir=' + encodeURIComponent(currentGalleryDir) : '';
  const srcUrl = '/photo?name=' + encodeURIComponent(name) + dirParam;
  document.getElementById('lb-name').textContent = name.toUpperCase();
  document.getElementById('lb-idx').textContent = (lightboxIndex + 1) + ' of ' + galleryPhotos.length;
  document.getElementById('lb-res').textContent = cfg.res === 'sxga' ? '1280x1024' : '1600x1200';
  document.getElementById('lb-flash').textContent = cfg.flash ? 'Auto flash' : 'Flash off';
  document.getElementById('lb-delay').textContent = cfg.delayMs ? ((cfg.delayMs/1000) + 's delay') : 'No delay';
  document.getElementById('lb-img').src = srcUrl;
  const dl = document.getElementById('lb-dl');
  dl.href = srcUrl + '&dl=1';
  dl.download = name;

  const start = Math.max(0, Math.min(galleryPhotos.length - 5, lightboxIndex - 2));
  const end = Math.min(galleryPhotos.length, start + 5);
  let stripHtml = '';
  for (let i = start; i < end; i++) {
    const tName = galleryPhotos[i];
    stripHtml += '<button class="lb-thumb' + (i === lightboxIndex ? ' active' : '') + '" onclick="openLightboxAt(' + i + ')">'
      + '<img src="/photo?name=' + encodeURIComponent(tName) + dirParam + '" alt=""></button>';
  }
  document.getElementById('lb-strip').innerHTML = stripHtml;
}

function stepLightbox(delta) {
  if (currentLightboxIsPreview || !galleryPhotos.length) return;
  const next = (lightboxIndex + delta + galleryPhotos.length) % galleryPhotos.length;
  openLightboxAt(next);
}

function closeLightbox() {
  document.getElementById('lightbox').classList.remove('open');
}

async function deleteCurrentPhoto() {
  if (currentLightboxIsPreview || !galleryPhotos.length) return;
  const target = galleryPhotos[lightboxIndex];
  if (!confirm('Delete ' + target + '?')) return;
  try {
    const body = new URLSearchParams({ type:'photo', name:target, dir:currentGalleryDir || '' });
    const d = await fetch('/delete', { method:'POST', headers:{'Content-Type':'application/x-www-form-urlencoded'}, body }).then(r=>r.json());
    if (!d.ok) { showToast('Delete failed'); return; }
    closeLightbox();
    const q = currentGalleryDir ? ('?dir=' + encodeURIComponent(currentGalleryDir)) : '';
    const refreshed = await fetch('/list' + q, {cache:'no-store'}).then(r=>r.json());
    renderGallery(refreshed, currentGalleryDir);
    showToast('Photo deleted');
  } catch(e) { showToast('Connection error'); }
}

function openSettings() {
  draftCfg = { ...cfg };
  document.getElementById('ssid-input').value = draftCfg.ssid || '';
  document.getElementById('password-input').value = draftCfg.password || '';
  syncSettingsDraftUI();
  showScreen('screen-settings');
}

function setSettingField(key, val) {
  draftCfg[key] = val;
  syncSettingsDraftUI();
}

function toggleFlashSetting() {
  draftCfg.flash = !draftCfg.flash;
  syncSettingsDraftUI();
}

function syncSettingsDraftUI() {
  document.getElementById('set-mode-analog').classList.toggle('active', draftCfg.mode === 'analog');
  document.getElementById('set-mode-digital').classList.toggle('active', draftCfg.mode === 'digital');
  [0, 500, 2000].forEach(ms => document.getElementById('set-delay-' + ms).classList.toggle('active', draftCfg.delayMs === ms));
  document.getElementById('set-res-uxga').classList.toggle('active', draftCfg.res === 'uxga');
  document.getElementById('set-res-sxga').classList.toggle('active', draftCfg.res === 'sxga');
  document.getElementById('set-gain-16x').classList.toggle('active', draftCfg.gain === '16x');
  document.getElementById('set-gain-64x').classList.toggle('active', draftCfg.gain === '64x');
  document.getElementById('set-flash-switch').classList.toggle('on', !!draftCfg.flash);
}

async function saveSettings() {
  const ssid = document.getElementById('ssid-input').value.trim();
  const password = document.getElementById('password-input').value.trim();
  const body = new URLSearchParams({
    mode: draftCfg.mode,
    delayMs: String(draftCfg.delayMs),
    res: draftCfg.res,
    gain: draftCfg.gain,
    flash: draftCfg.flash ? '1' : '0',
    ssid,
    password
  });
  try {
    const d = await fetch('/settings', { method:'POST', headers:{'Content-Type':'application/x-www-form-urlencoded'}, body }).then(r=>r.json());
    if (!d.ok) {
      showToast(d.error === 'bad_password' ? 'Password must be empty or >= 8 chars' : 'Settings save failed');
      return;
    }
    cfg = { ...draftCfg, ssid, password };
    appMode = cfg.mode;
    syncQuickControls();
    updateShootUI();
    showToast(d.reboot ? 'Saved — rebooting camera' : 'Settings saved');
  } catch(e) { showToast('Connection error'); }
}

function openRollSheet(dir, title) {
  if (!dir) return;
  sheetTargetDir = dir;
  document.getElementById('sheet-title').textContent = title || 'Roll options';
  document.getElementById('sheet-sub').textContent = dir;
  document.getElementById('sheet-modal').classList.add('open');
}
function closeRollSheet() {
  document.getElementById('sheet-modal').classList.remove('open');
}
function sheetOpenRename() {
  const target = sheetTargetDir;
  closeRollSheet();
  openRenameModal(target);
}
async function sheetDeleteRoll() {
  const dir = sheetTargetDir;
  closeRollSheet();
  if (!dir || !confirm('Delete this roll and all its photos?')) return;
  try {
    const body = new URLSearchParams({ type:'roll', dir });
    const d = await fetch('/delete', { method:'POST', headers:{'Content-Type':'application/x-www-form-urlencoded'}, body }).then(r=>r.json());
    if (!d.ok) { showToast('Delete failed'); return; }
    if (currentGalleryDir === dir) {
      currentGalleryDir = null;
      goToArchive();
    } else {
      loadArchive();
    }
    showToast('Roll deleted');
  } catch(e) { showToast('Connection error'); }
}

function openRenameModal(dir) {
  if (!dir) return;
  renameTargetDir = dir;
  document.getElementById('rename-current').textContent = dir;
  document.getElementById('rename-input').value = dir;
  document.getElementById('rename-modal').classList.add('open');
  setTimeout(() => document.getElementById('rename-input').focus(), 60);
}
function closeRenameModal() {
  renameTargetDir = null;
  document.getElementById('rename-modal').classList.remove('open');
}
async function submitRename() {
  if (!renameTargetDir) return;
  const newName = document.getElementById('rename-input').value.trim();
  if (!newName) { showToast('Enter a roll name'); return; }
  const oldDir = renameTargetDir;
  try {
    const body = new URLSearchParams({ dir: oldDir, name: newName });
    const d = await fetch('/rename', { method:'POST', headers:{'Content-Type':'application/x-www-form-urlencoded'}, body }).then(r=>r.json());
    if (!d.ok) { showToast('Rename failed'); return; }
    if (currentGalleryDir === oldDir) currentGalleryDir = d.newDir;
    closeRenameModal();
    showToast('Roll renamed');
    if (document.getElementById('screen-archive').classList.contains('active')) loadArchive();
    else if (document.getElementById('screen-gallery').classList.contains('active') && currentGalleryDir) {
      viewArchiveRoll(currentGalleryDir, activeFilm ? activeFilm.id : '');
    }
  } catch(e) { showToast('Connection error'); }
}

function startStatusPoll() {
  stopStatusPoll();
  statusPollTimer = setInterval(async () => {
    if (isCapturing || !document.getElementById('screen-shoot').classList.contains('active')) return;
    try {
      const d = await fetch('/status', { cache:'no-store' }).then(r=>r.json());
      updateHeaderState(d.sd !== false);
      const changedFrame = (d.frames !== framesTaken) || (d.seq && d.seq !== latestSeq);
      if (changedFrame) {
        framesTaken = d.frames;
        latestSeq = d.seq || latestSeq;
        if (d.lastFile) lastFilename = d.lastFile;
        updateShootUI();
        if (framesTaken > 0) {
          document.getElementById('vf-shimmer').classList.add('active');
          await loadLatestPreview(true);
        }
        if (appMode !== 'digital' && framesTaken >= 36) showToast('Roll full — develop now');
      }
    } catch(e) {}
  }, 1000);
}
function stopStatusPoll() {
  if (statusPollTimer) { clearInterval(statusPollTimer); statusPollTimer = null; }
}

let toastTimer;
function showToast(msg) {
  const t = document.getElementById('toast');
  t.textContent = msg;
  t.classList.add('show');
  clearTimeout(toastTimer);
  toastTimer = setTimeout(() => t.classList.remove('show'), 2400);
}
</script>
</body>
</html>
)rawhtml";

#endif
