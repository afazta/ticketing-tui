SETUP = cmake . -B build -DCMAKE_EXPORT_COMPILE_COMMANDS=1
COMPILE = cmake --build build
RUNWIN = .\out\bin\tiketing.exe
RUNLIN = ./out/bin/tiketing

.PHONY: setup compile run_linux run_windows

setup:
	$(SETUP) 

compile:
	$(COMPILE)

run_linux: compile
	$(RUNLIN) 

run_windows: compile
	$(RUNWIN) 