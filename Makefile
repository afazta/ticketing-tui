SETUP = cmake -S . -B build -G Ninja -DCMAKE_EXPORT_COMPILE_COMMANDS=1
COMPILE = cmake --build build
RUNWIN = .\out\bin\tiketing.exe
RUNLIN = ./out/bin/tiketing

.PHONY: setup compile run_linux run_windows

setup:
	$(SETUP) 

compile:
	$(COMPILE)

run_linux:
	$(RUNLIN) 

run_windows:
	$(RUNWIN) 
