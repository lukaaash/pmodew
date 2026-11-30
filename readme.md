# PMODE/W DOS Extender by Daredevil and Tran, with source code (MIT License)

This repository contains the source code of PMODE/W, a 32-bit Protected Mode
DOS extender for the Watcom C/C++ Compiler. PMODE/W was written by Charles
"Daredevil" Scheffold and Thomas "Tran" Pytel, and became a very popular tool
in the PC demoscene during the second half of 1990s. It was used in hundreds
of demos and 64K intros. Version 1.33 was published in 1997.

Originally, PMODE/W was closed-source software, unlike PMODE, its predecessor.
In 2018, the authors [published the source code](https://web.archive.org/web/20181112152140/http://www.sid6581.net/pmodew/)
at their website. Then, in 2023, they [republished the source](https://web.archive.org/web/20230803141135/http://www.sid6581.net/pmodew/)
under [MIT License](http://www.sid6581.net/pmodew/license.txt). As of 2026-11,
the original website is still [functional](http://www.sid6581.net/pmodew/).

File and directory names have been converted to lowercase, and the directory
structure has been reorganized. Source code, examples, and documentation have
been placed in their respective subdirectories. Object files and executables
from the source archive ([pmw133s.zip](http://www.sid6581.net/pmodew/pmw133src.zip))
have been removed, because their v1.33 version did not match the v1.34 in the
source archive. It's not clear whether there are any differences between the
published source code (marked v1.34) and the original v1.33 source used in
January 1997 to compile binaries for [pmw133.zip](https://hornet.org/code/hardware/pmode/pmw133.zip).
An older release, v1.24, is also available ([pmw124.zip](https://hornet.org/code/pmode/pmw124.zip)).

The source and build script have been updated to make it possible to produce
a compressed `pmodew.exe` stub like the original, which is less than 11 KB in
size. It can be bound using `pmwbind.exe` and configured using `pmwsetup.exe`.
The two utilities have been updated to compile with OpenWatcom without issues.

To compress the stub, an EXE compression tool is needed, along with a new
patching utility that adds the well-known copyright banner and a 21-byte config
header, both of which are needed to be present for `pmwsetup.exe` and
`pmwbind.exe` to work. The compression utility must not produce any relocations
in the resulting file, and its code must be compatible with the patching
utility. A suitable EXE packer is aPACK v1.00 by Jibz, and it compresses the
stub even better than the packer used to compress the old PMODE/W v1.33 from
1997. This means more space for your next DOS 64K intro! :-)

By tweaking `pmodew.asm` file, even smaller stubs equivalent to `pmodewi.exe`
or `pmodewic.exe` can be achieved. The compiled `pmodew.exe` has been tested
with dozens of old DOS demos and intros and it seems to be working fine.

Note: The compression ratio of `pmwlite.exe` is not very good. To achieve
much smaller executables, use `pmwbind.exe` only, and compress the executable
using [UPX](https://github.com/upx/upx).

To compile PMODE/W extender stub and the tools, you need:

- `tasm.exe` and `tlink.exe` from Turbo Assembler 4.0 or 4.1 for DOS. [TASM 4.1](https://github.com/zajo/TASM/)
- `apack.exe` from aPACK v1.00 ([original](https://ibsensoftware.com/products_aPACK.html)
  / [portable](https://github.com/pts/apack1p)).
- Watcom C or [OpenWatcom](https://github.com/open-watcom/open-watcom-v2).

PMODE/W is Copyright &copy; 1994-2023, Charles Scheffold and Thomas Pytel.

*Notes from PMODE/W authors:*
______

## Overview

PMODE/W is a DOS extender for the Watcom C/C++ package. It allows DOS programs
to run in full 32 bit protected mode, with access to all memory available in
the system. PMODE/W basically extends the DOS environment to protected mode and
provides a simple interface to the real mode DOS system services for your code.
PMODE/W takes care of all aspects of running the system in protected mode and
maintaining compatibility with the underlying real mode software. PMODE/W deals
with low level necessities such as descriptor tables, memory management, IRQ
and interrupt redirection, real/protected mode translation functions, exception
handling, and other miscellaneous aspects of running in protected mode. Your
code does not need to deal with specific aspects of different systems, such as
XMS/EMS/VCPI/DPMI availability. PMODE/W will run on top of almost any system
and provide common protected mode services to your program through the DPMI
interface specification, as well as most standard DOS functions extended for
protected mode use.

PMODE/W replaces DOS/4GW extender in the Watcom C/C++ package. Whereas DOS/4GW
requires a stub and an large external extender, PMODE/W is the stub and
extender in one. The generated executable contains the PMODE/W extender
within it as the stub. When run, PMODE/W will take care of setting up the
system and executing the protected mode portion of the program. PMODE/W has
the added advantage of allowing you to compress you protected mode programs.
PMODE/W is also completely interchangeable with DOS/4GW. You may plug PMODE/W
into almost any Watcom C/C++ programs without worry. So long as the program
does not use any DOS/4GW specific functions, the code will work fine. This
allows you to switch directly back to DOS/4GW if for any reason you are not
satisfied with PMODE/W. This also allows you to debug PMODE/W programs using
the Watcom debugger, as any uncompressed PMODE/W executable can be run with
DOS/4GW simply by executing it with DOS4GW.EXE.

Several years have gone into the development of PMODE/W. It is now a fairly
mature DOS extender, and has gone through its fair share of bugs and
incompatibilities. It is at this point, a very stable protected mode system.
Great pains have gone into the optimization and testing of PMODE/W. Our major
goals have been speed, size, and stability. We now feel that we have achieved
a good deal of those things. But don't take our word for it, try it yourself.
Just plug PMODE/W into any popular program out there which uses DOS/4GW.

To sum it up, if you are looking for a good solid, stable, and fast extender,
PMODE/W may be just what you need.

Here are some of the advantages of PMODE/W:

* No external extender required (everything needed to execute is in the EXE).
* Small size (less than 12k for the entire extender program).
* Compression of protected mode executables.
* Low extended memory overhead.
* Does not require ANY extended memory to load OR execute.
* Fast execution.
* FREE! 

_Important Note: PMODE/W is no longer supported by the authors (us). No claims
are made as to its current state of functionality so use it at your own risk.
If it kills your cat or something, don't say we didn't warn you._

___

## License

From the original website:

**7/27/2023 - PMODE/W is now released under the MIT License**

Copyright (c) 1994-2023 Charles Scheffold & Tomasz Pytel.

Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated documentation files (the "Software"), to deal in the Software without restriction, including without limitation the rights to use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of the Software, and to permit persons to whom the Software is furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
