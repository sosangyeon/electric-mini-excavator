import uuid, json
U = lambda: str(uuid.uuid4())
ROOT = "7d0c1b52-2a55-4c0e-9d5e-0a51f2b7c001"
P = 2.54
FONT = "(effects (font (size 1.27 1.27)))"

# part types: name -> (ref prefix, width, left pins, right pins); pin = (number, name, type)
ESP_L = [("1","3V3","power_out"),("2","EN","input"),("3","VP","input"),("4","VN","input"),("5","IO34","input"),("6","IO35","input"),
 ("7","IO32","bidirectional"),("8","IO33","bidirectional"),("9","IO25","bidirectional"),("10","IO26","bidirectional"),("11","IO27","bidirectional"),
 ("12","IO14","bidirectional"),("13","IO12","bidirectional"),("14","GND","power_in"),("15","IO13","bidirectional"),("16","D2","bidirectional"),
 ("17","D3","bidirectional"),("18","CMD","bidirectional"),("19","5V","power_in")]
ESP_R = [("20","GND","passive"),("21","IO23","bidirectional"),("22","IO22","bidirectional"),("23","TX","bidirectional"),("24","RX","bidirectional"),
 ("25","IO21","bidirectional"),("26","GND","passive"),("27","IO19","bidirectional"),("28","IO18","bidirectional"),("29","IO5","bidirectional"),
 ("30","IO17","bidirectional"),("31","IO16","bidirectional"),("32","IO4","bidirectional"),("33","IO0","bidirectional"),("34","IO2","bidirectional"),
 ("35","IO15","bidirectional"),("36","D1","bidirectional"),("37","D0","bidirectional"),("38","CLK","bidirectional")]
DRV_L = [("VIN","VIN","power_in"),("GND","GND","power_in"),("AIN1","AIN1","input"),("AIN2","AIN2","input"),("BIN1","BIN1","input"),("BIN2","BIN2","input"),
 ("SLP","nSLEEP","input"),("FLT","nFAULT","open_collector")]
DRV_R = [("VMM","VMM","passive"),("AOUT1","AOUT1","output"),("AOUT2","AOUT2","output"),("BOUT1","BOUT1","output"),("BOUT2","BOUT2","output"),
 ("AISEN","AISEN","passive"),("BISEN","BISEN","passive")]
TYPES = {
 "ESP32-DevKitC-V4": ("A", 25.4, ESP_L, ESP_R),
 "DRV8833-Carrier": ("U", 20.32, DRV_L, DRV_R),
 "Motor": ("M", 7.62, [("1","+","passive")], [("2","-","passive")]),
 "Battery-2S": ("BT", 12.7, [("1","+","power_out")], [("2","-","power_out")]),
 "Buck-5V": ("PS", 15.24, [("1","IN+","power_in"),("2","IN-","power_in")], [("3","OUT+","power_out"),("4","OUT-","passive")]),
 "SlipRing-6": ("SR", 15.24, [(f"U{i}",f"U{i}","passive") for i in range(1,7)], [(f"L{i}",f"L{i}","passive") for i in range(1,7)]),
}
def geom(name):
    _, w, L, R = TYPES[name]
    n = max(len(L), len(R)); h = (n+1)*P
    pins = {}
    for i,(num,nm,t) in enumerate(L): pins[num] = (-w/2-P, h/2-(i+1)*P, 0, nm, t)
    for i,(num,nm,t) in enumerate(R): pins[num] = ( w/2+P, h/2-(i+1)*P, 180, nm, t)
    return w, h, pins
def libsym(name):
    pre = TYPES[name][0]; w,h,pins = geom(name)
    s = f'(symbol "parts:{name}" (pin_names (offset 1.016)) (exclude_from_sim no) (in_bom yes) (on_board yes)\n'
    s += f' (property "Reference" "{pre}" (at 0 {h/2+1.27:.2f} 0) {FONT})\n (property "Value" "{name}" (at 0 {-h/2-1.27:.2f} 0) {FONT})\n'
    for p in ("Footprint","Datasheet","Description"):
        s += f' (property "{p}" "" (at 0 0 0) (effects (font (size 1.27 1.27)) (hide yes)))\n'
    s += f' (symbol "{name}_0_1" (rectangle (start {-w/2:.2f} {h/2:.2f}) (end {w/2:.2f} {-h/2:.2f}) (stroke (width 0.254) (type default)) (fill (type background))))\n'
    s += f' (symbol "{name}_1_1"\n'
    for num,(x,y,a,nm,t) in pins.items():
        s += f'  (pin {t} line (at {x:.2f} {y:.2f} {a}) (length 2.54) (name "{nm}" {FONT}) (number "{num}" {FONT}))\n'
    return s + ' )\n (embedded_fonts no))\n'

# placed parts: ref -> (type, x, y, value)
PARTS = {
 "BT1": ("Battery-2S", 40.64, 40.64, "2S Li-ion 7.4V"),
 "PS1": ("Buck-5V", 86.36, 40.64, "5V buck module"),
 "A1": ("ESP32-DevKitC-V4", 86.36, 111.76, "ESP32-DevKitC V4"),
 "SR1": ("SlipRing-6", 284.48, 50.8, "Slip ring 6-wire"),
}
for i in range(4): PARTS[f"U{i+1}"] = ("DRV8833-Carrier", 193.04, 50.8+i*50.8, "DRV8833 carrier")
MOTORS = ["TRACK_L","TRACK_R","BLADE","SLEW","SWING","BOOM","ARM","BUCKET"]
MVAL = {"TRACK_L":"N20 380:1 track L","TRACK_R":"N20 380:1 track R","BLADE":"Screw N20 blade","SLEW":"N20 298:1 slew","SWING":"Screw N20 swing","BOOM":"Screw N20 boom","ARM":"Screw N20 arm","BUCKET":"Screw N20 bucket"}
for i,m in enumerate(MOTORS): PARTS[f"M{i+1}"] = ("Motor", 358.14, 38.1+i*27.94, MVAL[m])

GPIO = {"TRACK_L":("7","8"),"TRACK_R":("9","10"),"BLADE":("11","12"),"SLEW":("15","32"),
        "SWING":("31","30"),"BOOM":("28","27"),"ARM":("25","22"),"BUCKET":("21","29")}
NETS = {}   # (ref,pin) -> net
def net(n, *pins):
    for p in pins: NETS[p] = n
net("+BATT", ("BT1","1"), ("PS1","1"), *[(f"U{i}","VIN") for i in range(1,5)])
net("GND", ("BT1","2"), ("PS1","2"), ("PS1","4"), ("A1","14"), *[(f"U{i}","GND") for i in range(1,5)])
net("+5V", ("PS1","3"), ("A1","19"))
SLIP = {"TRACK_L":(1,2),"TRACK_R":(3,4),"BLADE":(5,6)}
for i,m in enumerate(MOTORS):
    u = f"U{i//2+1}"; ch = "AB"[i%2]; mref = f"M{i+1}"
    net(f"{m}_IN1", ("A1",GPIO[m][0]), (u,f"{ch}IN1")); net(f"{m}_IN2", ("A1",GPIO[m][1]), (u,f"{ch}IN2"))
    if m in SLIP:
        a,b = SLIP[m]
        net(f"{m}_P_UP", (u,f"{ch}OUT1"), ("SR1",f"U{a}")); net(f"{m}_N_UP", (u,f"{ch}OUT2"), ("SR1",f"U{b}"))
        net(f"{m}_P", ("SR1",f"L{a}"), (mref,"1")); net(f"{m}_N", ("SR1",f"L{b}"), (mref,"2"))
    else:
        net(f"{m}_P", (u,f"{ch}OUT1"), (mref,"1")); net(f"{m}_N", (u,f"{ch}OUT2"), (mref,"2"))

out = ['(kicad_sch (version 20250114) (generator "eeschema") (generator_version "9.0") (uuid "%s") (paper "A3")' % ROOT,
       ' (title_block (title "Mini excavator wiring") (rev "1"))', ' (lib_symbols']
for t in TYPES: out.append(libsym(t))
out.append(' )')
STUB = 5.08
for ref,(t,X,Y,val) in PARTS.items():
    w,h,pins = geom(t)
    for num,(px,py,a,nm,ty) in pins.items():
        x, y = X+px, Y-py
        n = NETS.get((ref,num))
        if n is None:
            out.append(f' (no_connect (at {x:.2f} {y:.2f}) (uuid "{U()}"))'); continue
        dx = -STUB if a == 0 else STUB
        out.append(f' (wire (pts (xy {x:.2f} {y:.2f}) (xy {x+dx:.2f} {y:.2f})) (stroke (width 0) (type default)) (uuid "{U()}"))')
        ang, just = (180, "right") if a == 0 else (0, "left")
        out.append(f' (label "{n}" (at {x+dx:.2f} {y:.2f} {ang}) (effects (font (size 1.27 1.27)) (justify {just} bottom)) (uuid "{U()}"))')
    s = f' (symbol (lib_id "parts:{t}") (at {X:.2f} {Y:.2f} 0) (unit 1) (exclude_from_sim no) (in_bom yes) (on_board yes) (dnp no) (uuid "{U()}")\n'
    s += f'  (property "Reference" "{ref}" (at {X:.2f} {Y-h/2-1.27:.2f} 0) {FONT})\n  (property "Value" "{val}" (at {X:.2f} {Y+h/2+1.27:.2f} 0) {FONT})\n'
    for p in ("Footprint","Datasheet","Description"):
        s += f'  (property "{p}" "" (at {X:.2f} {Y:.2f} 0) (effects (font (size 1.27 1.27)) (hide yes)))\n'
    for num in pins: s += f'  (pin "{num}" (uuid "{U()}"))\n'
    s += f'  (instances (project "excavator" (path "/{ROOT}" (reference "{ref}") (unit 1)))))'
    out.append(s)
out.append(' (sheet_instances (path "/" (page "1")))\n (embedded_fonts no))')
open("excavator.kicad_sch","w",encoding="utf-8").write("\n".join(out)+"\n")
json.dump({"meta":{"filename":"excavator.kicad_pro","version":3},"schematic":{"legacy_lib_dir":"","legacy_lib_list":[]},"sheets":[[ROOT,"Root"]],"text_variables":{}}, open("excavator.kicad_pro","w"), indent=1)
json.dump({f"{r}.{p}":n for (r,p),n in NETS.items()}, open("intended_nets.json","w"), indent=1)
print(len(PARTS),"parts",len(set(NETS.values())),"nets")
