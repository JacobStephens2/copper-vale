# rule line + trained leaders -> a rule set the game can load
import json,sys
N=['site','extend','reach','loop','boost','recharge','cut','cutLoad','cutStart','cutEnd','scout','guardThreat','guardRisk','guardStart','travel','border','lateGrow','cutLoop','post']
BASE=[1,2,4,2,1,1,0,2,0,0,1,0,0,0,0]
R=[('Prospector','Grows fast and never cuts a line.'),('Breaker','Cuts your lines from the opening seconds.'),('Nightjar','Saves its cuts for the second half.'),('Warden','Never cuts. Posts guards and lets you waste your charges.')]
def rules(line,leads,name):
    w=line.split();v=list(map(int,w[:13]));p=list(map(int,w[13:28]));pay=[p[i] if i<15 else p[28-i] for i in range(29)];m=int(w[28])
    d=dict(name=name,offered=True,work=dict(extend=v[0],boost=v[1],scout=v[2],cut=v[3],watch=0,reset=v[4]),leg=v[5],outage=v[6],boost=v[7],scan=v[8],charges=v[9],stall=v[10],guardPay=v[11],capture=bool(v[12]),pay=None if p==BASE else pay,closed=[e for e in range(62) if m>>e&1])
    d['rivals']=[dict(name=R[k][0],habit=R[k][1],**{n:round(x,3) for n,x in zip(N,leads[k])}) for k in range(4) if k in leads]
    return d
def leads(f):
    L={}
    for l in open(f):
        if l.startswith('plan'):w=l.split();L[int(w[1])]=list(map(float,w[3:]))
    return L
if __name__=='__main__':
    line=[l for l in open(sys.argv[1]) if ' R ' in l][0].split(' R ')[1];print(json.dumps(rules(line,leads(sys.argv[1]),sys.argv[2])))
