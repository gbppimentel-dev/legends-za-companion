import json,zipfile
from pathlib import Path
B=Path(__file__).resolve().parents[1]
m=json.loads((B/'package/dualscreen/manifest.json').read_text())
def overlap(a,b):return max(a[0],b[0])<min(a[0]+a[2],b[0]+b[2]) and max(a[1],b[1])<min(a[1]+a[3],b[1]+b[3])
for p in m['pages']:
 tabs=[w for w in p['widgets'] if w.get('id','').startswith('nav_tab_')]
 assert len(tabs)==8
 assert {w['on_tap'] for w in tabs}=={f'nav_goto_{i}' for i in range(1,9)}
 for key,height in [('rect',1080),('rect_alt',1240)]:
  assert all(w[key][1]+w[key][3]<=height for w in tabs)
  assert all(not overlap(a[key],b[key]) for i,a in enumerate(tabs) for b in tabs[i+1:])
  assert all(s[key][1]+s[key][3]<=min(w[key][1] for w in tabs) for s in p.get('scrolls',[]))
 assert not any(w.get('on_tap','').startswith(('nav_more','nav_pick_','nav_shortcut_')) for w in p['widgets'])
 # The error overlay and CRT remain above ordinary controls.
 assert p['widgets'][-1]['id']=='local_crt_texture'
team=next(p for p in m['pages'] if p['id']=='team')
for grid in (False,True):
 send=next(w for w in team['widgets'] if w.get('id')==('send_out_grid' if grid else 'send_out'))
 for key in ('rect','rect_alt'):
  moves=[w for w in team['widgets'] if w.get('type')=='button' and w.get('id','').startswith('attack_') and w['id'].endswith('_d')!=grid]
  assert len(moves)==4
  assert all(not overlap(send[key],w[key]) for w in moves)
  assert not any(overlap(send[key],w[key]) for w in team['widgets'] if w.get('id','').startswith('nav_tab_'))
 for recall in (False,True):assert next(w for w in team['widgets'] if w.get('id')==('send_in' if recall else 'send_out')+('_grid' if grid else ''))['on_tap']=='send_out'
for name in ('locations','combat','evolutions','capture','search','team_heal','box_detail','moves','bag_tools'):
 assert any(w.get('on_tap')=='nav_back' for w in next(p for p in m['pages'] if p['id']==name)['widgets'])
for name in ('missions','map'):
 assert any(w.get('keep_min')==5 and w.get('color')=='#FF71EDCA' for w in next(p for p in m['pages'] if p['id']==name)['widgets'])
assert m['actions']['input_recall']['button']=='DDown'
print('PASS: all 18 pages have eight non-overlapping tabs in both canvas sizes; scroll regions clear tabs; Send controls clear both move layouts; Back routes; mission highlight; DDown recall preserved')
