import os
from pathlib import Path
os.chdir(Path(__file__).resolve().parents[1])
from pathlib import Path
import re,json
s=Path('src/i18n.hpp').read_text()
entries=[(json.loads('"'+a+'"'),json.loads('"'+b+'"')) for a,b in re.findall(r'\{L"((?:[^"\\]|\\.)*)",L"((?:[^"\\]|\\.)*)"\}',s)]
d={}
for line in Path('src/locales.tsv').read_text().splitlines():
 if not line:continue
 parts=line.split('|');assert len(parts)==8,parts[0];d[parts[0]]=parts[1:]
def get(en):
 if en in d:return d[en]
 clean=en.strip(' \r\n|=')
 if clean in d:
  at=en.index(clean);return [en[:at]+v+en[at+len(clean):] for v in d[clean]]
 if clean.endswith('…') and clean[:-1] in d:
  at=en.index(clean);return [en[:at]+v+'…'+en[at+len(clean):] for v in d[clean[:-1]]]
 if en.startswith('UPX GUI '):
  return [en.split('\r\n')[0]+'\r\n'+d['Native C++ interface / Windows x64'][i]+'\r\n\r\nCopyright © 2026 Caio Fonseca.\r\n'+d['All rights reserved.'][i]+'\r\n\r\n'+d['UPX credits'][i] for i in range(7)]
 if 'bytes' in en.lower() and en.endswith(': '):
  key=en.split(':')[0].rstrip('.')
  if key in d:
   keys=['Unprocessed bytes','Processed bytes (success)','Bytes reduced']
   return [d[key][i]+'.'*(max(len(d[k][i]) for k in keys)-len(d[key][i]))+': ' for i in range(7)]
 for suffix in [' (bytes)',' (%)']:
  if en.endswith(suffix) and en[:-len(suffix)] in d:return [v+suffix for v in d[en[:-len(suffix)]]]
 if en==' (UPX)':return [en]*7
 if en==' "file"':return [' "'+v+'"' for v in d['File']]
 if clean=='File:':return [en[:en.index('File:')]+v+': ' for v in d['File']]
 if ';' in en:
  parts=en.split(';');translated=[]
  for part in parts:
   if not part:translated.append(['']*7);continue
   vals=get(part)
   if vals is None:return None
   translated.append(vals)
  return [';'.join(v[i] for v in translated) for i in range(7)]
 return None
missing=[]
for pt,en in entries:
 if get(en) is None:missing.append(en)
print('\n'.join(dict.fromkeys(missing)))


assert not missing,missing
quote=lambda v:'L'+json.dumps(v,ensure_ascii=False)
rows=[]
for pt,en in entries:
 rows.append('    {'+', '.join(quote(v) for v in get(en))+'},')
Path('src/translations.hpp').write_text('// Generated from locales.tsv; order matches the catalog.\ninline constexpr const wchar_t* extra[][7]={\n'+'\n'.join(rows)+'\n};\n')
Path('src/locales.tsv').write_text(Path('src/locales.tsv').read_text())
