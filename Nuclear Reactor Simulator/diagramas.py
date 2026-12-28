from pathlib import Path
import math,re,sys
import resvg_py
from html import escape
root=Path(__file__).parent
doc=(root/'README.md').read_text(encoding='utf8')
parts=[]
holes=set()
links={}
for group,area in enumerate(re.split(r'### [1-5] · ',doc)[1:],1):
 for row in area.split('## Primeira ligação')[0].splitlines():
  if not row.startswith('| ') or ' → ' not in row:continue
  name,pins=[x.strip() for x in row.split('|')[1:3]]
  tag=name.split(' · ')[0]
  pins=pins.split(' → ')
  for pin in pins:
   if ' ' in pin:continue
   assert pin not in holes,pin
   holes.add(pin)
  if pins[0].startswith('Uno '):links[int(tag[1:])]=(pins[0][4:],pins[1])
  parts.append((group,tag,pins))
assert len(holes)==177,len(holes)
assert {p:h for p,h in links.values() if p.startswith('A') or p=='D6'}==dict(A0='F18',A1='G30',A2='F26',A3='J16',A4='I22',A5='Piezo +',D6='A16')
ink='#132e43';white='#ffffff';teal='#087469';metal='#586d80';purple='#733689'
colors=['#d43946','#1675ca','#008457','#ffc623']
v=[]
add=v.append
def label(x,y,t,size=17,c=ink,anchor='middle'):
 add(f'<text x="{x}" y="{y+size*.35}" font-family="Arial" font-size="{size}" font-weight="bold" text-anchor="{anchor}" fill="{c}">{escape(t)}</text>')
def rect(x,y,w,h,c,rad=4,edge='none'):
 add(f'<rect x="{x}" y="{y}" width="{w}" height="{h}" rx="{rad}" fill="{c}" stroke="{edge}" stroke-width="2"/>')
def dot(x,y,r,c,e=white):
 add(f'<circle cx="{x}" cy="{y}" r="{r}" fill="{c}" stroke="{e}" stroke-width="2"/>')
def badge(x,y,t,c=purple):
 w=max(30,9*len(t)+10)
 rect(x-w/2,y-12,w,24,c,5,white);label(x,y,t,14,white)
def line(pts,c,w=5):
 points=' '.join(f'{x},{y}' for x,y in pts)
 for width,col in [(w+4,white),(w,c)]:
  add(f'<polyline points="{points}" stroke="{col}" fill="none" stroke-width="{width}" stroke-linejoin="round" stroke-linecap="round"/>')
def pos(h):
 a,n=h[0],int(h[1:])
 if a in 'SPNZ':return 40+34*(n+.5+(n-1)//5),200+34*dict(S=0,P=1,N=17,Z=18)[a]
 k='JIHGFEDCBA'.index(a)
 return 40+34*n,319+34*k+(68 if k>=5 else 0)
def board():
 rect(24,166,1086,682,'#f3f5f6',20,'#b8cbd3')
 rect(58,492,1017,26,'#dbe2e6')
 for a in 'SPJIHGFEDCBANZ':
  rail=a in 'SPNZ'
  y=pos(a+'1')[1]
  if rail:
   c='#21649c' if a in 'SN' else '#d13643'
   line([(74,y+(-16 if a in 'SN' else 16)),(1060,y+(-16 if a in 'SN' else 16))],c,3)
  else:c=ink
  for x in [42,1091]:label(x,y,a,17,c)
  for n in range(1,26 if rail else 31):
   x,y=pos(a+str(n))
   rect(x-7,y-7,14,14,'#becbd3',2);rect(x-4,y-4,8,8,'#8294a0',1)
   if a in 'SJAN':label(x,y+dict(S=-31,J=-32,A=32,N=-32)[a],str(n),13,'#53677a')
def piezo(x,y):
 dot(x,y,54,ink,metal);dot(x,y,15,'#0a1116',metal)
 label(x-29,y-23,'+',21,white);label(x+29,y-23,'−',21,white)
def piece(g,n,h,all):
 if h[0].startswith('Uno'):
  if n=='W46':return
  t=h[0][4:];p=pos(h[1])
  if all:dot(*p,8,purple)
  else:badge(*p,t)
  return
 a=pos(h[0]);x,y=a
 if n=='Piezo':
  if all:dot(x,y,9,purple);return
  line([a,(x,716),(627,716),(627,602),(906,602)],ink)
  badge(x,y,'BZ−')
  piezo(948,619)
  label(746,569,'Piezo junto ao Uno',20)
  label(782,647,'+ em A5',19,teal);label(782,678,'− em A7',19)
  return
 b=pos(h[-1]);u,z=b;cx=(x+u)/2;cy=(y+z)/2
 if n.startswith('W'):
  i=int(n[1:]);c=ink if i in [25,26,27,28,29,40,41,42] else colors[0] if i in [37,39,43] else [teal,'#c45b0e','#226aab'][i%3]
  path=[a,b]
  if 31<=i<=34:
   side,lo,hi=[(570,713,539),(551,730,512),(1097,730,514),(1081,713,539)][i-31]
   path=[a,(x,lo),(side,lo),(side,hi),(u,hi),b];cx=u;cy=hi-38
  if i==40:path=[a,(610,286),(544,286),(544,744),b];cx=533
  if i==41:path=[a,(845,342),(845,500),(1109,500),(1109,742),b];cx=935;cy=743
  if i in [3,5,7,9,11]:cy-=30
  if 14<=i<=22:cy+=(-20 if i<19 else 20);cx+=14 if i<19 else -14
  if i in [37,39,42,43]:cx+=27
  if i==42:cy-=22
  line(path,c)
  for pt in [a,b]:dot(*pt,9,c)
  if not all:badges.append((cx,cy,n,c))
 elif re.fullmatch('R[0-9]+',n):
  i=int(n[1:]);ang=math.degrees(math.atan2(z-y,u-x))%180
  if i<=5:cx=x;ang=90
  if i==6:cx=557;ang=90
  if i==8:cy-=30
  if i==9:cy=480
  if i==10:cx-=18
  if i==11:cy=273;ang=0
  half=min(42,(math.dist(a,b)-27)/2)
  ends=[(cx+d*math.cos(math.radians(ang)),cy+d*math.sin(math.radians(ang))) for d in (-half,half)]
  if math.dist(a,ends[1])<math.dist(a,ends[0]):ends.reverse()
  for pt,end in zip([a,b],ends):
   route=[pt,end]
   if i==11:
    xx=994 if pt==a else 873
    route=[pt,(xx,383),(xx,cy),end]
   if i==9:route=[pt,(pt[0]-17,cy),end]
   if i==6 and pt==a:route=[pt,(cx,y),end]
   line(route,metal);dot(*pt,9,metal)
  bands='guba' if i<=5 else 'bnra' if i==6 else 'yvra' if i in [10,14] else 'bnnrb' if i==11 else 'rrnnb'
  add(f'<g transform="translate({cx} {cy}) rotate({ang}) scale({half/42} 1)">')
  rect(-42,-12,84,24,'#78c1f0' if len(bands)==5 else '#ffe3a2',7,'#604327')
  for at,ch in zip([-31,-17,-3,11,30] if len(bands)==5 else [-30,-14,2,27],bands):
   rect(at-3.5,-11,7,22,dict(b='#733408',r='#ed1922',n='#10171c',g='#008441',u='#1636c8',y='#fed226',v='#7525aa',a='#d99d02')[ch],0)
  add('</g>')
 elif n in ('C1','C2'):
  if n=='C1':cx=867;cy=524
  else:cx=564;cy=753
  for pt,sgn in zip([a,b],['+','−']):
   line([pt,(pt[0],cy),(cx,cy)],metal);dot(*pt,11,metal);label(*pt,sgn,16,white)
  dot(cx,cy,27,ink,metal);label(cx,cy,n,17,white)
 elif g==4:
  c=colors[['Vermelho','Azul','Verde','Amarelo'].index(n.split()[0])]
  idx=colors.index(c)
  line([a,b],metal)
  if idx in [1,2]:cy+=22 if idx==1 else -22
  dot(cx,cy,26,c);label(cx,cy,str(idx*5+int(n[-1])),17,white if idx!=3 else ink)
  for pt,s in [(a,'+'),(b,'−')]:dot(*pt,11,white,c);label(*pt,s)
 else:
  if n.startswith('B'):
   rect(cx-37,cy-38,74,76,ink,7);dot(cx,cy,27,colors[0] if n=='B1' else '#35526a')
   label(cx,cy,n,18,white)
  elif n in ['Potência','Refrigeração']:
   cy-=68
   for pin in h:line([pos(pin),(pos(pin)[0],cy)],metal)
   rect(cx-48,cy-51,96,102,colors[1],9,ink);dot(cx,cy,32,'#115594')
   label(cx,cy,'P1' if n=='Potência' else 'P2',18,white)
  elif n=='TMP36':badge(cx,cy-25,'TMP',ink)
  else:
   dot(cx+10,cy-28,19,teal);label(cx+10,cy-28,'L',17,white)
   badge(*a,'C',teal);badge(*b,'E',teal);return
  for pin in h:dot(*pos(pin),9,ink)
def group(x,y):add(f'<g transform="translate({x} {y})">')
def end():add('</g>')
for i,t in enumerate(['Alimentação e potenciómetros','Botões','Matriz de LEDs','Polaridade e numeração','Sensores e som','Conjunto']):
 group(-10+1120*(i%2),-106+776*(i//2))
 label(30,143,f'{i+1}   {t}',25,ink,'start')
 board()
 badges=[]
 def order(item):
  n=item[1]
  return 0 if n.startswith('W') else 1 if n.startswith('R') else 2
 for g,n,h in sorted(parts,key=order):
  if g==i+1 or i==5:piece(g,n,h,i==5)
 for args in badges:badge(*args)
 end()
base=''.join(v)
v.clear()
def uno(x,y):
 group(x,y)
 rect(0,0,752,335,teal,14,ink)
 pins={}
 for j,names in enumerate([['A5','A4','A3','A2','A1','A0','VIN','GND','GND','5V','3V','RST','IO','NC'],[str(k) for k in range(14)]+['GND','REF','DA','CL']]):
  for k,n in enumerate(names):
   xx=58+k*33+((16 if k>=8 else 0) if j else (31 if k>=6 else 0))
   yy=311 if j else 24
   rect(xx-14,yy-15,28,30,'#101e2b')
   rect(xx-8,yy-8,16,16,'#020a11',1,metal)
   label(xx,277 if j else 57,n,13,white)
   if not j or k<14:pins[('D' if j else '')+n]=(x+xx,y+yy)
 rect(662,178,116,110,'#bac5ce',5,metal);label(719,231,'USB',22)
 rect(660,16,108,66,ink);rect(77,108,345,84,'#142d37')
 for k in range(14):
  for yy in [96,192]:rect(90+23*k,yy,12,12,'#bec9d0')
 label(251,150,'ATmega328P',22,'#adc4c9');label(526,144,'UNO R3',30,white)
 end()
 return pins
sets=[[38,36,2,1],[46,48,44,45],[4,6,8,10,12],[18,23,47,13,24]]
assert sorted(links)==sorted(sum(sets,[]))
for i,title in enumerate(['Alimentação e cursores','Sensores, teclado e som','Colunas dos LEDs','Retornos e B1']):
 group(-10+1120*(i%2),1375*(i//2))
 label(30,46,f'{i+7}   Uno  /  {title}',26,ink,'start')
 analog=i<2
 by=-75 if analog else 465
 group(0,by);board();end()
 ux,uy=(310,984) if analog else (66,88)
 pins=uno(ux,uy)
 ends=[]
 for j,w in enumerate(sets[i]):
  pin,h=links[w];a,b=pins[pin]
  c=[purple,'#1668b5',teal,'#c45b0e','#aa3345'][j]
  if w in [1,2,13,24]:c={1:ink,2:'#ce2844',13:'#ce2844',24:'#936700'}[w]
  ex=40 if analog else 878
  ey=uy+45+j*46
  badge(ex+30,ey,f'W{w:02}',c);label(ex+76,ey,pin+' → '+h,20,ink,'start')
  if w==46:
   piezo(322,864)
   line([(a,b),(a,938),(294,938),(294,902)],c)
   dot(a,b,10,c);label(200,850,'− para A7',19,ink)
   continue
  xx,yy=pos(h);yy+=by
  bend=[[862,890,928,950],[0,822,873,930],[479,507,535,563,588],[482,540,604,473,507]][i][j]
  off=16 if w in [18,24,44,47,48,38,36,2] else 0 if w in [1,13] else -15
  if w==23:off=-32
  if w==18:off=20
  line([(a,b),(a,bend),(xx+off,bend+(-36 if analog else 36)),(xx+off,yy+(18 if analog else -18)),(xx,yy)],c,7)
  ends.append((a,b,xx,yy,c,w))
 for a,b,xx,yy,c,w in ends:
  dot(a,b,10,c);dot(xx,yy,11,c)
  if w in [1,2,13,24]:badge(xx-32,yy,f'{w:02}',c)
  else:badge(xx,yy+(-31 if analog else 31),f'{w:02}',c)
 end()
more=''.join(v)
def render(file,h,data):
 svg=f'<svg xmlns="http://www.w3.org/2000/svg" width="2240" height="{h}"><rect width="100%" height="100%" fill="white"/>{data}</svg>'
 (root/file).write_bytes(resvg_py.svg_to_bytes(svg_string=svg,width=3584))
render('ligacoes.png',2750,more)
render('montagem.png',5078,base+'<g transform="translate(0 2328)">'+more+'</g>')
