"""Check package integrity and the repository's publication boundary."""
from pathlib import Path
import json,re
R=Path(__file__).resolve().parents[1]
m=json.loads((R/'package/dualscreen/manifest.json').read_text())
p=json.loads((R/'package/package.json').read_text())
assert p['version']==json.loads((R/'fork.json').read_text())['version']
assert p['title_id']==m['title_id']=='0100F43008C44000'
for w in (w for p in m['pages'] for w in p['widgets']):
 for key in ('src','src_format'):
  s=w.get(key,'')
  if s.startswith('file:') and '%' not in s:assert (R/'package/dualscreen'/s[5:]).is_file(),s
for f in [*list((R/'src').rglob('*')),*list((R/'vendor').rglob('*')),*list((R/'package').rglob('*'))]:
 if not f.is_file():continue
 assert f.suffix.lower() not in ('.nsp','.xci','.nup','.keys','.jks','.keystore','.so','.dll'),f
 if f.suffix in ('.cpp','.h','.py','.json','.map','.txt'):
  text=f.read_text(errors='replace')
  assert not re.search(r'/Users/[^/]+/|/sdcard/|dabd8661|github_pat_[A-Za-z0-9_]+|ghp_[A-Za-z0-9]{20,}',text),f
print('PASS: version/title consistency, local assets, source-only vendor files, no personal paths/device IDs or game packages.')
