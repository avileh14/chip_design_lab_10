# create_lab10_project.tcl - creates (or updates) the Lab 10 Vivado project: <repo>/vivado/lab_10.xpr
#
# The sources are REFERENCED from the repo (src/, mem/, constr/, tb/), not copied into the project,
# so "git pull" or "git checkout <branch>" updates them in Vivado as well (Vivado asks to reload
# a file that changed on disk).
# Vivado does not scan the folders by itself: after a file was added to src/ or tb/ (or deleted),
# run this script again - it adds only the missing files and removes files that no longer exist
# on disk. Nothing else in the project changes (the chosen simulation top is kept).
#
# The project files (vivado/lab_10.xpr, vivado/lab_10.*/) are in .gitignore - every one of us
# creates the project locally with this script.
#
# Usage (Vivado Tcl console, from any folder):
#   source C:/Users/<user>/chip_design_course/chip_design_lab_10/vivado/create_lab10_project.tcl
# or from a terminal in the repo folder:
#   vivado -mode batch -source vivado/create_lab10_project.tcl

set script_dir [file dirname [file normalize [info script]]]
set root       [file normalize [file join $script_dir ..]]
set proj_name  lab_10
set part       xc7a100tcsg324-1                      ;# Nexys A7-100T (same part as Labs 5-8)
set xpr        [file join $script_dir $proj_name.xpr]

# every .sv in tb/ is added to the simulation sources.
# Vivado compiles ALL enabled simulation files for every simulation, so one testbench that
# does not compile stops all of them. Lab 9 testbenches that were not updated to the Lab 10
# code yet are added but DISABLED (shown in the project, not compiled).
# when a TB is updated for Lab 10, remove its name from this list and run the script again.
set disabled_tbs {}

# --- open or create the project ---
if {[llength [get_projects -quiet]] && [get_property NAME [current_project]] ne $proj_name} {
    close_project
}
if {[llength [get_projects -quiet]] == 0} {
    if {[file exists $xpr]} {
        open_project $xpr
        puts "opened: $xpr"
    } else {
        create_project $proj_name $script_dir -part $part
        set_property target_language Verilog [current_project]
        puts "created: $xpr"
    }
}

# add a file to a fileset only if it is not there yet
proc add_missing {fileset path} {
    if {[llength [get_files -quiet -of_objects [get_filesets $fileset] $path]] == 0} {
        add_files -norecurse -fileset $fileset $path
        puts "added to $fileset: [file tail $path]"
    }
}

# remove files that were deleted from the repo
proc remove_deleted {fileset} {
    foreach f [get_files -quiet -of_objects [get_filesets $fileset]] {
        if {![file exists $f]} {
            remove_files -fileset $fileset $f
            puts "removed from $fileset (not on disk): [file tail $f]"
        }
    }
}

# --- design sources: every .sv in src/ ---
foreach f [lsort [glob -nocomplain [file join $root src *.sv]]] {
    add_missing sources_1 $f
}
# --- ROM contents: every .mem in mem/ (read by rom.sv with $readmemh, by file name only).
# As project files they are found by synthesis and copied by Vivado to the simulation folder.
foreach f [lsort [glob -nocomplain [file join $root mem *.mem]]] {
    add_missing sources_1 $f
}
# --- IP: every .xci kept in the repo (Vivado regenerates the HDL in lab_10.gen/ from it) ---
# Vivado keeps each IP in a fileset of its own (not in sources_1), so look it up by IP name
foreach f [lsort [glob -nocomplain [file join $script_dir $proj_name.srcs sources_1 ip * *.xci]]] {
    if {[llength [get_ips -quiet [file rootname [file tail $f]]]] == 0} {
        add_files -norecurse $f
        puts "added IP: [file tail $f]"
    }
}
remove_deleted sources_1

# --- constraints: every .xdc in constr/ ---
foreach f [lsort [glob -nocomplain [file join $root constr *.xdc]]] {
    add_missing constrs_1 $f
}
remove_deleted constrs_1

# --- testbenches: every .sv in tb/ (also helper files like c_fifo.sv - the TB FIFO model) ---
foreach p [lsort [glob -nocomplain [file join $root tb *.sv]]] {
    add_missing sim_1 $p
    set f [get_files -of_objects [get_filesets sim_1] $p]
    if {[lsearch -exact $disabled_tbs [file tail $p]] >= 0} {
        set_property is_enabled false $f
    } else {
        set_property is_enabled true $f
    }
}
remove_deleted sim_1

# --- tops ---
set_property top chip_top [get_filesets sources_1]
# simulation top: tb_img_reader the first time only - later keep what was chosen with "Set as Top"
set sim_top [get_property top [get_filesets sim_1]]
if {($sim_top eq "" || [lsearch -exact $disabled_tbs "$sim_top.sv"] >= 0) &&
    [llength [get_files -quiet -of_objects [get_filesets sim_1] *tb_img_reader.sv]]} {
    set_property top tb_img_reader [get_filesets sim_1]
}
# run every simulation until $finish (the default stops after 1000 ns)
set_property -name {xsim.simulate.runtime} -value {-all} -objects [get_filesets sim_1]

update_compile_order -fileset sources_1
update_compile_order -fileset sim_1

puts "--- sources_1 ---"
foreach f [get_files -of_objects [get_filesets sources_1]] { puts "  [file tail $f]" }
puts "--- IP ---"
foreach ip [get_ips -quiet] { puts "  $ip" }
puts "--- sim_1 (testbenches) ---"
foreach f [get_files -quiet -of_objects [get_filesets sim_1]] {
    if {[get_property is_enabled $f]} { puts "  [file tail $f]" } else { puts "  [file tail $f]   (disabled - not updated to Lab 10 yet)" }
}
puts "simulation top: [get_property top [get_filesets sim_1]]"
puts "project ready: $xpr"
