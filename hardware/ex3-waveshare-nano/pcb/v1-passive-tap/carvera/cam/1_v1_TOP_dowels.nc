;@MKR|BEGIN
;@MKR|SCHEMA|v=1.0.0
;@MKR|MACHINE|id=CA1|name=Carvera Air
;@MKR|MATERIAL|id=1511001150100002|name3=1.5mm Blank PCB Boards - Single Sided / 100mm * 150mm|name1=PCB|name2=PCB
;@MKR|STOCK|id=cuboid|length=150|width=100|height=1.5|diameter=50
;@MKR|ORIGIN|id=0|type_name=topFrontLeft|x=-75|y=-50|z=0.75
;@MKR|CAM|id=makera-pcb|name=echenon-generate-carvera-cam|v=1.0.0
;@MKR|UNIT|value=mm
;@MKR|MAXFEEDRATE|value=3000
;@MKR|TOOL|number=1|id=111218200000|name=3.175*2*12mm Drill|type=Drill|handlediameter=3.175|sticklength=0|shoulderlength=12|flutelength=12|diameter=2|tipdiameter=2|cornerradius=0|angle=0|halfAngle=0
;@MKR|TIME|seconds=38.3
;@MKR|TOOLPATH|number=1|tool_number=1|name=[T1] STEP1_Dowel Pins
;@MKR|END

G90 G21
;@MKR|TOOLPATH_START|toolpath_number=1
; T1-3.175*2*12mm Drill (alignment dowel pins)
T1 M6
S10000 M3
G4 P2
G0 Z15
G0 Z3
G0 X5 Y5
G1 Z-1 F200
G0 Z1
G1 Z-0.5 F600
G1 Z-2 F200
G0 Z1
G1 Z-1.5 F600
G1 Z-3 F200
G0 Z1
G1 Z-2.5 F600
G1 Z-4 F200
G0 Z1
G1 Z-3.5 F600
G1 Z-5 F200
G0 Z1
G1 Z-4.5 F600
G1 Z-6 F200
G0 Z1
G1 Z-5.5 F600
G1 Z-7 F200
G0 Z1
G1 Z-6.5 F600
G1 Z-8 F200
G0 Z1
G0 Z3
G0 Z3
G0 X145 Y5
G1 Z-1 F200
G0 Z1
G1 Z-0.5 F600
G1 Z-2 F200
G0 Z1
G1 Z-1.5 F600
G1 Z-3 F200
G0 Z1
G1 Z-2.5 F600
G1 Z-4 F200
G0 Z1
G1 Z-3.5 F600
G1 Z-5 F200
G0 Z1
G1 Z-4.5 F600
G1 Z-6 F200
G0 Z1
G1 Z-5.5 F600
G1 Z-7 F200
G0 Z1
G1 Z-6.5 F600
G1 Z-8 F200
G0 Z1
G0 Z3
G0 Z15
M05
G28
M02
