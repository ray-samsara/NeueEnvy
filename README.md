<h3 align="center">Neue Envy</h3>
<p align="center"><i>Version: 0.0.1</i></p>

<br>

>[!WARNING]
> Neue Envy is experimental software. It is still in development and parts of this software
> are largely unfinished. Expect bugs.

Neue Envy is a complete rewrite of [envy-cpp](https://github.com/ray-samsara/envy-cpp).

There are two folders in the root of this repository:

- `EnvyCore`: (a.k.a. libenvy internally) implements the Envy bytecode langauge in C99. It's written to be easily vendored and embeddable in other software.
- `EnvyCommandline`: is a reference implementation of `EnvyCore`'s calls written in C++.

## Using Neue Envy
Neue Envy can be used by directly using the **EnvyCore** library or by using **EnvyCommandline**.

### Building
**Dependencies**

Both EnvyCore and EnvyCommandline vendor all their dependencies. The licenses for them are in `/<EnvyCore OR EnvyCommandline>/Vendor/<Dependency/`.

On `/EnvyCore`, run `make`.

EnvyCore can be compiled in any platform or environment that is UNIX **OR** atleast is able to have an UNIX environment/subsystem, this includes:
- Linux
- \*BSD (untested)
- macOS (untested)
- Microsoft Windows (MinGW, MSYS2, Cygwin etc)

<br>

To build the reference CLI for EnvyCore, run `./build.sh` on `/EnvyCommandline`.

### Envy CLI
Run `./path/to/envy -h` to get started on using EnvyCommandline.

## License
```
Copyright 2026 Ray Samsara

Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated documentation files (the “Software”), to deal in the Software without restriction, including without limitation the rights to use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of the Software, and to permit persons to whom the Software is furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED “AS IS”, WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
```