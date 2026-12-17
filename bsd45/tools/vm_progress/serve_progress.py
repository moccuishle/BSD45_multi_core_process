#!/usr/bin/env python3
import json, os, sys, time, threading
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer

HERE = os.path.dirname(os.path.abspath(__file__))
BSD = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE)
import monitor_progress as mp

PORT = int(sys.argv[1]) if len(sys.argv) > 1 else 8765
SERIAL = os.environ.get('VM_PROGRESS_SERIAL') or os.path.join(BSD, 'build', 'vmware', 'bsd45', 'vmbatch2.log')
TOTAL_UTIL = 54
TOTAL_VM = 193

_lock = threading.Lock()
_cache = {'t': 0.0, 's': None}
_base = {'t': None, 'done': 0}

def read_stats():
    now = time.time()
    with _lock:
        if now - _cache['t'] < 1.2 and _cache['s'] is not None:
            return _cache['s']
    s = mp.snapshot()
    u = s.get('/tmp/clr/utilcode') or {'o': [], 'logs': [], 'intc': 0}
    v = s.get('/tmp/clr/vm') or {'o': [], 'logs': [], 'intc': 0}
    # recent completed vm objects: need inode order; fall back to alpha list
    recent = sorted(v['o'])[-12:]
    done = len(u['o']) + len(v['o'])
    serial_tail = ''
    done_flag = False
    rc = None
    try:
        txt = open(SERIAL, 'rb').read().decode('utf-8', 'replace').replace('\r', '')
        lines = [l for l in txt.splitlines() if l.strip()]
        for l in lines:
            if l.startswith('RC='):
                rc = l[3:].strip()
        done_flag = ('VMBATCH_DONE' in txt) or (rc is not None)
        serial_tail = '\n'.join(lines[-8:])[:1200]
    except Exception:
        pass
    if done_flag:
        u['logs'] = sorted(set(u['logs']) - set(u['o']))
        v['logs'] = sorted(set(v['logs']) - set(v['o']))
        total_logs = len(u['logs']) + len(v['logs'])
        if total_logs == 0:
            fails = []
        else:
            fails = ['utilcode/' + x for x in u['logs']] + ['vm/' + x for x in v['logs']]
    else:
        fails = None
    out = {
        'ts': time.strftime('%H:%M:%S', time.localtime(now)),
        'utilcode': {'o': len(u['o']), 'total': TOTAL_UTIL, 'logs': len(u['logs']),
                     'recent': sorted(u['o'])[-6:]},
        'vm': {'o': len(v['o']), 'total': TOTAL_VM, 'logs': len(v['logs']),
               'intc': v['intc'], 'recent': recent, 'pending': v['logs'][:12]},
        'done': done, 'total': TOTAL_UTIL + TOTAL_VM,
        'finished': done_flag, 'rc': rc, 'fails': fails,
        'serial_tail': serial_tail,
        'ts_unix': now,
    }
    with _lock:
        _cache['t'] = now
        _cache['s'] = out
        if _base['t'] is None:
            _base['t'] = now; _base['done'] = done
    out['pct'] = round(100.0 * done / out['total'], 1)
    elapsed = max(1.0, now - (_base['t'] or now))
    rate = (done - (_base['done'] if _base['done'] is not None else done)) / elapsed
    if done_flag:
        out['rate'] = None; out['eta_sec'] = None
    else:
        out['rate'] = round(rate, 3)
        out['eta_sec'] = int(max(0, (out['total'] - done) / rate)) if rate > 0.02 else None
    return out

HTML = r'''<!DOCTYPE html>
<html lang="zh-CN">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>BSD45 6核 CLR 批量编译 · 实时计数</title>
<style>
:root{--bg:#f4f6fb;--panel:#ffffff;--ink:#111827;--muted:#6b7280;--line:#e5e7eb;--ok:#059669;--okbg:#ecfdf5;--run:#2563eb;--runbg:#eff6ff;--warn:#b45309;--warnbg:#fffbeb;--red:#dc2626;--redbg:#fef2f2;}
@media (prefers-color-scheme: dark){:root{--bg:#0b1220;--panel:#111827;--ink:#f9fafb;--muted:#9ca3af;--line:#1f2937;--ok:#34d399;--okbg:#064e3b;--run:#60a5fa;--runbg:#1e3a8a;--warn:#fbbf24;--warnbg:#78350f;--red:#f87171;--redbg:#7f1d1d;}}
*{box-sizing:border-box}
body{margin:0;background:var(--bg);color:var(--ink);font-family:"Segoe UI","Microsoft YaHei",system-ui,sans-serif;padding:24px}
.wrap{max-width:1180px;margin:0 auto}
header{display:flex;justify-content:space-between;align-items:flex-end;gap:12px;flex-wrap:wrap;margin-bottom:18px}
h1{font-size:22px;margin:0 0 4px}
.sub{color:var(--muted);font-size:13px}
.pill{display:inline-flex;align-items:center;gap:8px;padding:6px 12px;border-radius:999px;font-size:13px;font-weight:600;background:var(--runbg);color:var(--run)}
.pill.ok{background:var(--okbg);color:var(--ok)}
.dot{width:8px;height:8px;border-radius:50%;background:currentColor;animation:pulse 1.4s infinite}
@keyframes pulse{50%{opacity:.25}}
.big{display:grid;grid-template-columns:1.25fr 1fr 1fr;gap:16px;margin-bottom:16px}
@media(max-width:820px){.big{grid-template-columns:1fr}}
.card{background:var(--panel);border:1px solid var(--line);border-radius:16px;padding:20px 22px;box-shadow:0 1px 2px rgba(0,0,0,.04)}
.label{font-size:13px;color:var(--muted);letter-spacing:.04em;margin-bottom:10px}
/* odometer style counter */
.count{display:flex;align-items:baseline;gap:10px;font-variant-numeric:tabular-nums}
.digits{display:flex;gap:6px}
.digit{font-size:58px;line-height:1;font-weight:800;letter-spacing:-.03em;font-variant-numeric:tabular-nums}
.slash{font-size:26px;color:var(--muted);font-weight:600}
.tot{font-size:28px;font-weight:700;color:var(--muted)}
.bar{height:10px;background:var(--line);border-radius:999px;overflow:hidden;margin-top:16px}
.fill{height:100%;width:0;border-radius:999px;background:linear-gradient(90deg,#2563eb,#10b981);transition:width .6s cubic-bezier(.2,.8,.2,1)}
.meta{display:flex;justify-content:space-between;margin-top:10px;font-size:13px;color:var(--muted)}
.row{display:grid;grid-template-columns:1fr 1fr;gap:16px}
@media(max-width:820px){.row{grid-template-columns:1fr}}
.cards{display:grid;grid-template-columns:1fr 1fr;gap:14px}
@media(max-width:820px){.cards{grid-template-columns:1fr}}
.mini .count{padding:2px 0}
.mini .digit{font-size:44px}
.tags{display:flex;flex-wrap:wrap;gap:6px;margin-top:12px}
.tag{font-size:12px;padding:3px 8px;border-radius:6px;background:var(--bg);border:1px solid var(--line);color:var(--muted);font-family:Consolas,monospace}
.tag.ok{background:var(--okbg);color:var(--ok);border-color:transparent}
.tag.run{background:var(--runbg);color:var(--run);border-color:transparent}
.tag.bad{background:var(--redbg);color:var(--red);border-color:transparent}
.mono{font-family:Consolas,"Courier New",monospace;font-size:12px;white-space:pre-wrap;word-break:break-all;background:var(--bg);border:1px solid var(--line);border-radius:10px;padding:12px;max-height:160px;overflow:auto;color:var(--muted)}
.note{font-size:12px;color:var(--muted);margin-top:10px;line-height:1.6}
.kv{display:flex;gap:18px;flex-wrap:wrap;margin-top:12px;font-size:13px}
.kv b{font-weight:700}
.live{display:inline-block;width:7px;height:7px;border-radius:50%;background:var(--ok);margin-right:6px;animation:pulse 1.4s infinite}
</style>
</head>
<body>
<div class="wrap">
  <header>
    <div>
      <h1>BSD45 · 6 核 cfe→gcc 批量编译</h1>
      <div class="sub">utilcode 54 + vm 193 = 247 个目标 · 数据源：客机 boot.jlfs 实时盘点 · 每 2 秒刷新</div>
    </div>
    <div id="status" class="pill"><span class="dot"></span><span id="statusText">连接中…</span></div>
  </header>

  <div class="big">
    <div class="card">
      <div class="label">总进度 · 已出 .o</div>
      <div class="count"><div class="digits" id="totalDigits"></div><span class="slash">/</span><span class="tot" id="totalTot">247</span></div>
      <div class="bar"><div class="fill" id="totalFill"></div></div>
      <div class="meta"><span id="pct">0%</span><span id="rate"></span></div>
    </div>
    <div class="card mini">
      <div class="label">utilcode</div>
      <div class="count"><div class="digits" id="utilDigits"></div><span class="slash">/</span><span class="tot">54</span></div>
      <div class="bar"><div class="fill" id="utilFill"></div></div>
      <div class="meta"><span id="utilMeta"></span><span id="utilTime"></span></div>
    </div>
    <div class="card mini">
      <div class="label">vm</div>
      <div class="count"><div class="digits" id="vmDigits"></div><span class="slash">/</span><span class="tot">193</span></div>
      <div class="bar"><div class="fill" id="vmFill"></div></div>
      <div class="meta"><span id="vmMeta"></span><span id="vmTime"></span></div>
    </div>
  </div>

  <div class="row">
    <div class="card">
      <div class="label">当前并发中 / 失败待归类（日志仍在、尚无 .o）</div>
      <div class="tags" id="pending"><span class="tag">—</span></div>
      <div class="note" id="failNote">运行中时这些主要是正在进行中的 cfe/gcc 目标；待 make 结束后再区分失败。</div>
      <div class="label" style="margin-top:16px">最近完成的 vm 目标</div>
      <div class="tags" id="recent"><span class="tag">—</span></div>
    </div>
    <div class="card">
      <div class="label">客机串口状态</div>
      <div class="kv"><span><span class="live"></span>轮询 <b id="ts">--:--:--</b></span><span>进行中翻译 <b id="intc">0</b></span><span>估算速率 <b id="rateB">–</b></span></div>
      <div class="label" style="margin-top:16px">串口日志末尾</div>
      <div class="mono" id="serial">…</div>
    </div>
  </div>
</div>

<script>
function renderDigits(el, value, total){
  const s = String(value).padStart(String(total).length, '0');
  if (el.dataset.v !== s) {
    el.dataset.v = s; el.innerHTML = '';
    for (const ch of s) { const d = document.createElement('span'); d.className = 'digit'; d.textContent = ch; el.appendChild(d); }
  }
}
function fmtEta(sec){ if(sec==null) return '—'; if(sec<60) return sec+' 秒'; const m=Math.floor(sec/60), s=sec%60; return m+' 分 '+s+' 秒'; }
async function tick(){
  try{
    const r = await fetch('/api/stats', {cache:'no-store'});
    const d = await r.json();
    const st = document.getElementById('status');
    st.className = 'pill' + (d.finished ? ' ok' : '');
    document.getElementById('statusText').textContent = d.finished ? ('编译轮结束' + (d.rc!=null?(' RC='+d.rc):'')) : '编译进行中';
    document.querySelector('#status .dot').style.display = d.finished ? 'none' : '';
    renderDigits(document.getElementById('totalDigits'), d.done, d.total);
    document.getElementById('totalTot').textContent = d.total;
    document.getElementById('totalFill').style.width = d.pct + '%';
    document.getElementById('pct').textContent = d.pct + '%';
    document.getElementById('rate').textContent = d.finished ? '已完成' : ('速率 ' + (d.rate||0).toFixed(2) + ' 个/秒 · 预计剩余 ' + fmtEta(d.eta_sec));
    renderDigits(document.getElementById('utilDigits'), d.utilcode.o, 54);
    document.getElementById('utilFill').style.width = (100*d.utilcode.o/54)+'%';
    document.getElementById('utilMeta').textContent = '日志 ' + d.utilcode.logs;
    document.getElementById('utilTime').textContent = d.utilcode.o>=54 ? '✔ 全部完成' : '';
    renderDigits(document.getElementById('vmDigits'), d.vm.o, 193);
    document.getElementById('vmFill').style.width = (100*d.vm.o/193)+'%';
    document.getElementById('vmMeta').textContent = '日志 ' + d.vm.logs;
    document.getElementById('vmTime').textContent = '';
    const pg = document.getElementById('pending');
    if (d.finished && d.fails) {
      pg.innerHTML = '';
      if (d.fails.length===0) pg.innerHTML = '<span class="tag ok">全部目标成功，无失败</span>';
      else d.fails.forEach(f => { const t=document.createElement('span'); t.className='tag bad'; t.textContent=f; pg.appendChild(t); });
      document.getElementById('failNote').textContent = '本轮 make 已结束：红色为失败目标，下一步逐类修复后只重跑这些目标。';
    } else {
      pg.innerHTML = '';
      const list = (d.vm.pending||[]).map(x=>'vm/'+x).concat((d.utilcode.recent||[]).length?[]:[]);
      if (d.vm.pending && d.vm.pending.length) d.vm.pending.forEach(x=>{ const t=document.createElement('span'); t.className='tag run'; t.textContent='vm/'+x; pg.appendChild(t); });
      else pg.innerHTML = '<span class="tag">暂无进行中的日志</span>';
      document.getElementById('failNote').textContent = '运行中：标签为正在 cfe/gcc 翻译或编译中的目标（尚不能判定失败）。';
    }
    const rc = document.getElementById('recent'); rc.innerHTML='';
    (d.vm.recent||[]).forEach(x=>{ const t=document.createElement('span'); t.className='tag ok'; t.textContent=x; rc.appendChild(t); });
    if (!(d.vm.recent||[]).length) rc.innerHTML='<span class="tag">—</span>';
    document.getElementById('intc').textContent = d.vm.intc;
    document.getElementById('ts').textContent = d.ts;
    document.getElementById('rateB').textContent = d.finished ? '—' : ((d.rate||0).toFixed(2)+' 个/秒');
    document.getElementById('serial').textContent = d.serial_tail || '…';
  }catch(e){
    document.getElementById('statusText').textContent = '等待服务…';
    document.getElementById('status').className = 'pill';
  }
}
tick(); setInterval(tick, 2000);
</script>
</body>
</html>'''

class H(BaseHTTPRequestHandler):
    def log_message(self, *a):
        pass
    def do_GET(self):
        if self.path.startswith('/api/stats'):
            body = json.dumps(read_stats(), ensure_ascii=False).encode('utf-8')
            self.send_response(200)
            self.send_header('Content-Type', 'application/json; charset=utf-8')
            self.send_header('Cache-Control', 'no-store')
            self.send_header('Content-Length', str(len(body)))
            self.end_headers()
            self.wfile.write(body)
        elif self.path.startswith('/favicon'):
            self.send_response(204); self.end_headers()
        else:
            body = HTML.encode('utf-8')
            self.send_response(200)
            self.send_header('Content-Type', 'text/html; charset=utf-8')
            self.send_header('Cache-Control', 'no-store')
            self.send_header('Content-Length', str(len(body)))
            self.end_headers()
            self.wfile.write(body)

if __name__ == '__main__':
    print('serving on http://127.0.0.1:%d/' % PORT, flush=True)
    ThreadingHTTPServer(('127.0.0.1', PORT), H).serve_forever()
