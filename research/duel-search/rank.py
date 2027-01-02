"""python3 rank.py results/hard-round.txt   (--top 20 first prints bare lines for the next stage)
Rule sets by average score, pulled down when they have few runs."""
import collections, sys
runs = collections.defaultdict(list)
files = sys.argv[1:]
top = 0
if files[0] == '--top':
    top, files = int(files[1]), files[2:]
for file in files:
    for line in open(file):
        if ' R ' in line:
            stats, rules = line.strip().split(' R ')
            runs[rules].append(stats.split())
def mean(rows, key, n=1):
    v = [[float(x) for x in r[r.index(key) + 1 : r.index(key) + 1 + n]] for r in rows]
    return [sum(c) / len(v) for c in zip(*v)]
def score(rows):
    return (mean(rows, 'OBJ')[0] * len(rows) - 1) / (len(rows) + 1)
ranked = sorted(runs.items(), key=lambda x: -score(x[1]))
if top:
    for rules, _ in ranked[:top]:
        print('x R ' + rules)
    sys.exit()
print('score runs plans lowest comebacks landed  value of grow/early/late/guard  rules')
for rules, rows in ranked[:15]:
    plans = [float(r[r.index('DIST') + 1]) for r in rows]
    print(f"{score(rows):5.2f} {len(rows):4} {sum(plans)/len(plans):5.2f} {min(plans):6.2f} {mean(rows,'cb')[0]:8.0%} {mean(rows,'hits')[0]:7.2f}  "
          + ' '.join(f'{x:.2f}' for x in mean(rows, 'u', 4)) + '  ' + rules)
