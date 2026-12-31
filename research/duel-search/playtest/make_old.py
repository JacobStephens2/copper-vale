# classic with the four rivals trained for it -> old.json
import json, os, sys
here = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(here, '..'))
from mkrules import rules, leads
f = os.path.join(here, '..', 'results', 'classic-rivals.txt')
line = [l for l in open(f) if ' R ' in l][0].split(' R ')[1]
json.dump(rules(line, leads(f), 'Classic'), open(os.path.join(here, 'old.json'), 'w'))
