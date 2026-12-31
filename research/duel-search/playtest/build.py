#!/usr/bin/env python3
"""python3 build.py old.json new.json [game.html]  ->  out/index.html, out/game.html

old.json and new.json have the shape of an entry in lineRuleSets. The page only ever sees two
neutral ids. read.cjs knows which is which: tern = old, moth = new.
"""
import hashlib, json, os, sys

here = os.path.dirname(os.path.abspath(__file__))
old, new = (json.load(open(p)) for p in sys.argv[1:3])
source = sys.argv[3] if len(sys.argv) > 3 else os.path.join(here, '../../../copper-vale.prototype.html')
game = open(source, encoding='utf-8').read()

def blind(rules):
    assert len(rules['rivals']) == 4 and all(rules['rivals']), 'each set needs four trained rivals'
    rivals = [{**r, 'name': 'Rival', 'habit': ''} for r in rules['rivals']]
    return {**rules, 'name': '', 'offered': False, 'rivals': rivals}

sets = {'tern': blind(old), 'moth': blind(new)}
# Answers from different builds must not be pooled.
stamp = hashlib.sha256((json.dumps([old, new], sort_keys=True) + game).encode()).hexdigest()[:8]

def patch(a, b):
    global game
    assert game.count(a) == 1, f'{game.count(a)} matches: {a[:80]!r}'
    game = game.replace(a, b)

patch('<title>Copper Vale · The winter contract</title>', '<title>Copper Vale</title>')
patch('<button class="tour" id="tour" onclick="toggleTour()">', '<button class="tour" id="tour" style="display:none" onclick="toggleTour()">')
patch('<button onclick="setup()">New match</button>', '<button onclick="lineMode.pause();tell(\'leave\')">Leave match</button>')
patch('    <script id="line-rules">', '    <script>globalThis.COPPER_VALE_RULES=' + json.dumps(sets, ensure_ascii=False).replace('<', '\\u003c') + '</script>\n    <script id="line-rules">')
# Nell teaches classic's numbers, so she would give the version away.
patch("""'toggle', true) +
                (!started ? btn('Learn with Nell', 'tour') : '')""", "'toggle', true)")
patch("btn('Score breakdown', 'report', true) + btn('Play again', 'start')", "btn('Continue →', 'done', true) + btn('Score breakdown', 'report')")
patch("""          explain,
          linked,
""", """          explain,
          linked,
          done: () => tell('next'),
""")
patch("const ruleName = () => (rulesId === 'classic' ? '' : ' · ' + L.ruleSets[rulesId].name)", "const ruleName = () => ''")
patch("return { start, play, toggle, restore, settings: () => enabled }", "return { start, play, toggle, restore, settings: () => enabled, hush: (on) => ctx?.[on ? 'suspend' : 'resume']() }")

# What the match reports
patch("""        function start(s, p, crew, job) {
          if (job.k === 'cut') s.cuts[p]--
""", """        const diary = (s) =>
          (s.diary ??= { orders: [], extend: 0, boost: 0, cut: 0, scout: 0, watch: 0, hits: [0, 0], blocked: [0, 0] })
        function start(s, p, crew, job) {
          if (!p) {
            const d = diary(s)
            d[job.k]++
            if (d.orders.length < 12) d.orders.push({ t: s.t, k: job.k, i: job.i })
          }
          if (job.k === 'cut') s.cuts[p]--
""")
patch("              watcher.job = plan(s, watcher.at, { k: 'reset', i: watcher.at })\n", """              watcher.job = plan(s, watcher.at, { k: 'reset', i: watcher.at })
              diary(s).blocked[p]++
""")
patch("              s.off[i] = rules.outage\n", """              const before = power(s, rules).rate[1 - p]
              s.off[i] = rules.outage
              if (power(s, rules).rate[1 - p] < before) diary(s).hits[p]++
""")
patch("          const { changed, followUpStatus } = L.tick(game)\n", """          game.began ??= performance.now()
          const { changed, followUpStatus } = L.tick(game)
""")
patch("""          if (game.t === L.limit) {
            running = false
            sound.play(
""", """          if (game.t === L.limit) {
            running = false
            tell('result', game)
            sound.play(
""")
patch("""            if (!canvas.getContext('webgl2', { antialias: true, alpha: true })) {
              exit()
""", """            if (!canvas.getContext('webgl2', { antialias: true, alpha: true })) {
              exit()
              document.body.style.visibility = 'hidden'
              return tell('unsupported')
""")
patch("""      openMatch()
      window.addEventListener('pagehide', saveMatch)
      document.addEventListener('visibilitychange', () => {
        if (document.hidden) saveMatch()
      })
""", """      document.body.style.visibility = 'hidden'
      function tell(type, game = lineMode.active() ? lineMode.snapshot().game : null) {
        const message = { type }
        if (game) {
          const d = LineGame.diary(game)
          const [west, east] = game.score
          const [halfWest, halfEast] = game.history[1] ?? [null, null]
          Object.assign(message, {
            set: game.rules, seed, style: game.style, west, east, halfWest, halfEast, ticks: game.t,
            winner: game.t < LineGame.limit ? null : west > east ? 'west' : east > west ? 'east' : 'draw',
            seconds: game.began === undefined ? 0 : Math.round((performance.now() - game.began) / 1000),
            orders: d.orders, extend: d.extend, boost: d.boost, cut: d.cut, scout: d.scout, guard: d.watch,
            hits: d.hits[0], blocked: d.blocked[0], rivalHits: d.hits[1], rivalBlocked: d.blocked[1],
          })
        }
        parent.postMessage(message, '*')
      }
      window.addEventListener('message', (e) => {
        if (e.source !== parent) return
        const { type, set, label } = e.data ?? {}
        if (type === 'stop') {
          lineMode.exit()
          sound.hush(true)
          document.body.style.visibility = 'hidden'
        }
        if (type === 'play' && Object.hasOwn(LineGame.ruleSets, set)) {
          lineMode.exit()
          for (const dialog of document.querySelectorAll('dialog[open]')) dialog.close()
          style = +e.data.style
          seed = +e.data.seed
          document.querySelector('h1').textContent = label
          document.body.style.visibility = ''
          sound.hush(false)
          lineMode.choose(set)
          lineMode.start()
          if (lineMode.active()) tell('playing')
        }
      })
      parent.postMessage({ type: 'ready' }, '*')
""")
patch("limit, ruleSets, rulesOf,", "limit, ruleSets, rulesOf, diary,")

page = open(os.path.join(here, 'page.html'), encoding='utf-8').read()
assert page.count('BUILD_STAMP') == 1
os.makedirs(os.path.join(here, 'out'), exist_ok=True)
for name, text in ('index.html', page.replace('BUILD_STAMP', stamp)), ('game.html', game):
    open(os.path.join(here, 'out', name), 'w', encoding='utf-8').write(text)
print('build', stamp)
