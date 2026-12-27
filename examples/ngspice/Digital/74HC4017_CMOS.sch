<Qucs Schematic 24.3.0>
<Properties>
  <View=0,0,1480,720,1,0,0>
  <Grid=10,10,1>
  <DataSet=74HC4017_CMOS.dat>
  <DataDisplay=74HC4017_CMOS.dpl>
  <OpenDisplay=0>
  <Script=74HC4017_CMOS.m>
  <RunScript=0>
  <showFrame=0>
  <FrameText0=Title>
  <FrameText1=Drawn By:>
  <FrameText2=Date:>
  <FrameText3=Revision:>
</Properties>
<Symbol>
</Symbol>
<Components>
  <Lib X1 1 400 300 60 -146 0 0 "Digital_HC_CMOS" 0 "74HC4017" 0>
  <Vdc V1 1 40 230 18 -26 0 1 "5 V" 1>
  <Vrect V2 1 120 230 18 -26 0 1 "5 V" 1 "0.5 ms" 1 "0.5 ms" 1 "10 ns" 0 "10 ns" 0 "0.5 ms" 0>
  <Vpulse V3 1 200 380 18 -26 0 1 "0 V" 1 "5 V" 1 "2.2 ms" 1 "2.4 ms" 1 "10 ns" 0 "10 ns" 0>
  <GND * 1 40 260 0 0 0 0>
  <GND * 1 120 260 0 0 0 0>
  <GND * 1 200 410 0 0 0 0>
  <GND * 1 310 240 0 0 0 0>
  <GND * 1 400 440 0 0 0 0>
  <.TR TR1 1 40 440 0 61 0 0 "lin" 1 "0" 1 "15 ms" 1 "1501" 1 "Trapezoidal" 0 "2" 0 "1 ns" 0 "1e-16" 0 "150" 0 "0.001" 0 "1 pA" 0 "1 uV" 0 "26.85" 0 "1e-3" 0 "1e-6" 0 "1" 0 "CroutLU" 0 "no" 0 "yes" 0 "0" 0>
</Components>
<Wires>
  <40 140 40 200 "" 0 0 0 "">
  <40 140 400 140 "" 0 0 0 "">
  <400 140 400 160 "VCC" 420 110 8 "">
  <120 200 330 200 "CLK" 150 170 20 "">
  <310 240 330 240 "" 0 0 0 "">
  <200 300 330 300 "MR" 250 270 20 "">
  <200 300 200 350 "" 0 0 0 "">
  <470 200 530 200 "Q0" 540 190 40 "">
  <470 220 530 220 "Q1" 540 210 40 "">
  <470 240 530 240 "Q2" 540 230 40 "">
  <470 260 530 260 "Q3" 540 250 40 "">
  <470 280 530 280 "Q4" 540 270 40 "">
  <470 300 530 300 "Q5" 540 290 40 "">
  <470 320 530 320 "Q6" 540 310 40 "">
  <470 340 530 340 "Q7" 540 330 40 "">
  <470 360 530 360 "Q8" 540 350 40 "">
  <470 380 530 380 "Q9" 540 370 40 "">
  <470 400 530 400 "CO" 540 390 40 "">
</Wires>
<Diagrams>
  <Rect 860 150 560 100 3 #c0c0c0 1 00 0 0 0.001 0.015 0 0 5 5.5 1 -1 1 1 315 0 225 1 0 0 "time" "" "">
	<"ngspice/tran.v(clk)" #0000ff 0 3 0 0 0>
	<"ngspice/tran.v(mr)" #ff0000 0 3 0 0 0>
  </Rect>
  <Rect 860 320 560 120 3 #c0c0c0 1 00 0 0 0.001 0.015 0 0 5 5.5 1 -1 1 1 315 0 225 1 0 0 "time" "" "">
	<"ngspice/tran.v(q0)" #0000ff 0 3 0 0 0>
	<"ngspice/tran.v(q1)" #ff0000 0 3 0 0 0>
	<"ngspice/tran.v(q2)" #009900 0 3 0 0 0>
	<"ngspice/tran.v(q3)" #aa00aa 0 3 0 0 0>
	<"ngspice/tran.v(q4)" #ff8800 0 3 0 0 0>
  </Rect>
  <Rect 860 500 560 120 3 #c0c0c0 1 00 0 0 0.001 0.015 0 0 5 5.5 1 -1 1 1 315 0 225 1 0 0 "time" "" "">
	<"ngspice/tran.v(q5)" #00aaaa 0 3 0 0 0>
	<"ngspice/tran.v(q6)" #777700 0 3 0 0 0>
	<"ngspice/tran.v(q7)" #000000 0 3 0 0 0>
	<"ngspice/tran.v(q8)" #ff66aa 0 3 0 0 0>
	<"ngspice/tran.v(q9)" #66aaff 0 3 0 0 0>
  </Rect>
  <Rect 860 660 560 100 3 #c0c0c0 1 00 0 0 0.001 0.015 0 0 5 5.5 1 -1 1 1 315 0 225 1 0 0 "time" "" "">
	<"ngspice/tran.v(co)" #0000ff 0 3 0 0 0>
  </Rect>
</Diagrams>
<Paintings>
  <Text 200 520 12 #000000 0 "74HC4017 as transistor level CMOS circuit:\nno mixed signal simulation, no .spiceinit settings.\nV3 resets the counter once at 2.2 ms.">
</Paintings>
