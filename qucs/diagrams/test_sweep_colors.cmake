cmake_minimum_required(VERSION 3.10)
# Exercise the ordinary schematic reader and SVG exporter without a display.
file(MAKE_DIRECTORY "${TEST_DIR}")
if(NOT DEFINED ENV{QT_QPA_PLATFORM})
  set(ENV{QT_QPA_PLATFORM} "offscreen")
endif()
set(ENV{HOME} "${TEST_DIR}")
set(ENV{USERPROFILE} "${TEST_DIR}")

file(WRITE "${TEST_DIR}/sweep.dat" [=[<Qucs Dataset 0.0.17>
<indep x 3>
  1
  2
  3
</indep>
<indep R 2>
  10
  20
</indep>
<dep out.v x R>
  1
  1
  1
  2
  2
  2
</dep>
]=])

function(export_sweep mode show_legend)
  set(schematic [=[<Qucs Schematic 1.0.0>
<Properties>
  <View=0,0,600,400,1,0,0>
  <DataSet=sweep.dat>
</Properties>
<Symbol>
</Symbol>
<Components>
</Components>
<Wires>
</Wires>
<Diagrams>
  <Rect 30 280 400 190 3 #c0c0c0 1 00 1 -1 0.2 1 1 -1 0.5 1 1 -1 0.5 1 315 0 225 0 0 0 "" "" "">
    <"out.v" #226688 2 3 0 0 0 @mode@>
    <legend vis="@show_legend@" x="10" y="10"/>
  </Rect>
</Diagrams>
<Paintings>
</Paintings>
]=])
  string(CONFIGURE "${schematic}" schematic @ONLY)
  set(stem "${TEST_DIR}/sweep-${mode}-${show_legend}")
  file(WRITE "${stem}.sch" "${schematic}")
  execute_process(COMMAND "${QUCS}" -p -i "${stem}.sch" -o "${stem}.svg"
    WORKING_DIRECTORY "${TEST_DIR}" RESULT_VARIABLE status TIMEOUT 30)
  if(NOT status STREQUAL "0")
    message(FATAL_ERROR "Qucs-S could not export ${stem}.sch: ${status}")
  endif()
  file(READ "${stem}.svg" svg)
  foreach(expected IN LISTS ARGN)
    string(FIND "${svg}" "${expected}" offset)
    if(offset EQUAL -1)
      message(FATAL_ERROR "Missing '${expected}' in ${stem}.svg")
    endif()
  endforeach()
endfunction()

# With the legend hidden these stroke colors can only come from the curves.
export_sweep(2 0 "stroke=\"#0000ff\"" "stroke=\"#ff0000\"")
export_sweep(2 1 "out.v (R = 10)" "out.v (R = 20)")
export_sweep(1 0 "stroke=\"#00ffff\"" "stroke=\"#ffff00\"")
export_sweep(0 0 "stroke=\"#226688\"")
