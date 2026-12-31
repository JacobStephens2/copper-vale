import json,os
os.chdir(os.path.dirname(os.path.abspath(__file__)))
rules=json.load(open('rules.json'))
s=open('../../../copper-vale.prototype.html').read()
tag='<script id="line-rules">'
assert s.count(tag)==1
s=s.replace(tag,'<script>globalThis.COPPER_VALE_RULES='+json.dumps({'next':rules}).replace('<','\\u003c')+'</script>\n    '+tag)
open('game.html','w').write(s)
