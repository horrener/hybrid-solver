# Building and Installing
----------- -

To clone repository use

`
git clone --recursive git@github.com:horrener/hybrid-solver.git
`

Download mingw compiler at https://winlibs.com/

## Installing dependencies
- - -
### Qt

To build graphical editor Qt6.4+ is required. 
### Windows

1. Download Qt Installer at https://www.qt.io/download-open-source.
2. Run file and choose mingw 11.2.0 version
3. Put path to binaries into env variables.
- - -
### Boost

### Windows

Build Boost 1.64.0+ from source

1. Navigate to `%boost_root\tools\build`.
2. Run `bootstrap.bat mingw`.
3. Run `b2 install --prefix="PREFIX"`, where PREFIX is path where Boost.Build will be placed.
4. Navigate back to boost root folder and run `PREFIX\b2.exe toolset=gcc variant=debug,release link=shared,static address-model=64`
5. Add `%boost_root%\stage\lib` to env variables
6. Add `%boost_root%` to `BOOST_ROOT` evn variable
- - - 
### GraphViz

1. Download Graphviz at https://graphviz.org/download/
2. Run installation file and add `\bin` to env variables


