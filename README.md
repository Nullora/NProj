# NProj (`np`)

NProj is an early-stage C++ command-line project manager. Its current working command initializes a project configuration file in the current directory. The code also defines configuration structures for project build preferences and NDep settings, but most of those settings are data fields only; automatic project generation and dependency management are not implemented yet.

## Current features

- `np init <project-name>` creates `.nframe/proj.n` in the current working directory and writes a default XML configuration containing the project name.
- The config model includes a C++ standard value, optional automatic directory, `.gitignore`, and Makefile settings, an NDep library list, and NProj/NDep configuration values.
- XML reading and writing are provided by the bundled [pugixml](https://pugixml.org/) library.

## Build

The Makefile expects a C++20 compiler called `clang++` and links against `bcrypt` and `z` (as commonly available in the intended Windows/MinGW setup). From the repository root, run:

```sh
make
```

This builds `code/build/np.exe`. The Makefile also has an `a` target that rebuilds and then runs the executable with the sample argument `a`, and an `r` target that runs the existing executable with that argument.

## Use

Run the executable from the directory where you want the project config created:

```sh
code/build/np.exe init MyProject
```

On success, the command reports the project name and creates:

```text
.nframe/
+-- proj.n
```

The command refuses to initialize when `.nframe/proj.n` already exists. Choose another working directory or move the existing config before initializing there.

## Configuration format

`proj.n` is an XML file. A newly initialized file has these top-level sections:

- `<proj>`: project name and C++ standard, automatic-generation preferences for directories, `.gitignore`, and Makefile, plus an `<nlibs>` list.
- `<npconfig>`: NProj settings, including the `cc_allowed` value.
- `<ndepconfig>`: NDep settings for Visual Studio solutions, directory and metadata debugging, and forced signing.

The default project name comes from the `init` argument. Other values start with defaults such as `/unk/`, `/def/`, or `false`. The code contains a config reader as well as the writer, but the current CLI does not expose a command to inspect or edit these settings.

## Commands and development status

The command table currently recognizes `init`, `fix`, and `exec`. Only `init` has a handler. `fix` and `exec` are placeholders and currently fall through to an internal error response. Output helpers for displaying project and NDep details exist in the source, but are not connected to a CLI command.

The parser also recognizes a `-cc=value` flag name, but flags are not applied to configuration yet. Unknown dash-prefixed arguments are not handled safely in the current parser, so avoid passing flags. The `init` command expects a project name; without one it prints usage information.

## Project layout

```text
code/
+-- build/np.exe          # Build output
+-- include/
|   +-- config.hpp        # Config data, XML loading/writing
|   +-- parse.hpp         # Command and argument parsing
|   +-- prints.hpp        # Project/config display helpers
|   +-- statics.hpp       # Command, flag, and error registries
+-- libs/pugi/            # Bundled pugixml source and headers
+-- src/main.cpp          # Program entry point
Makefile
README.md
```

## Dependencies

- A compiler with C++20 support (`g++` in the provided Makefile)
- The `bcrypt` and `z` libraries required by the Makefile's link options
- The bundled pugixml source; no separate pugixml installation is needed
