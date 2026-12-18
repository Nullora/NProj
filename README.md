# NProj (`np`)

NProj is an early-stage C++20 command-line project-management and project-scaffolding tool. It stores project metadata in an XML file under `.nframe/`, then uses that metadata to generate a basic project layout, Makefile, `.gitignore`, and compiler configuration from templates.

The executable is implemented as a small command dispatcher in `code/include/parse.hpp`. Configuration modeling and XML persistence are implemented in `code/include/config.hpp`; template loading and generated-file creation are implemented in `code/include/cae.hpp` (Config Automatic Execution).

## How AI is used in this project
- I only used AI to write this README, as you will be able to tell once you read it lol. 

## Features

- **Project initialization** with `np init <project-name>`.
- **XML project configuration** saved to `.nframe/proj.n` using the bundled pugixml library.
- **Project metadata** for the project name, C++ version, template selections, automatic-generation switches, and NDep libraries.
- **NProj settings** through the `<npconfig>` section, including cross-communication configuration.
- **NDep settings** through the `<ndepconfig>` section, including Visual Studio solution, directory-debug, metadata-debug, and forced-signing options.
- **Template execution** with `np exec`, which imports templates, substitutes project values, creates directories, and writes generated files.
- **Makefile template substitution** using `!{PROJNAME}!`, `!{CPPSTD}!`, `!{LIBS}!`, and `!{RUN_ARG}!` keywords.
- **Template selection commands** for the C++ value, Makefile template, and `.gitignore` template.
- **Project and NDep display helpers** in `code/include/prints.hpp` for formatting configuration details.
- **Bundled XML dependency** in `code/libs/pugi/`, so pugixml source is built with the project.

## Commands

Run the executable from the directory that should contain the project configuration.

### Initialize a project

```text
code/build/np.exe init MyProject
```

This creates `.nframe/proj.n` and initializes it with the project name, `/unk/` as the C++ value, `/def/` template names for directories, `.gitignore`, Makefile, and compile flags, enabled automatic-generation attributes, an empty `<nlibs>` list, and default NProj/NDep configuration values. Initialization fails if `.nframe/proj.n` already exists.

### Execute the configured template

```text
code/build/np.exe exec
```

The command reads `.nframe/proj.n`, imports the selected Makefile, `.gitignore`, and compile-flags templates, substitutes supported keywords, creates the standard directories, and writes:

```text
Makefile
.gitignore
compile_flags.txt
data/
docs/
code/build/
code/include/
code/src/
code/libs/
```

### Change project template values

```text
code/build/np.exe setcpp 20
code/build/np.exe setmkf custom-makefile-template
code/build/np.exe setgig custom-gitignore-template
```

These commands update `<proj><cpp>`, `<proj><mkfile>`, and `<proj><gitignore>` in `.nframe/proj.n`, respectively.

The `fix` command is recognized but currently returns `not added yet.`. Invoking the program without a command, without a required value, or with an unknown command returns a usage or error message.

## Template keywords

Template substitution uses the `!{KEYWORD}!` delimiter format:

| Keyword | Current replacement |
| --- | --- |
| `!{PROJNAME}!` | Project name from the XML configuration |
| `!{CPPSTD}!` | Configured C++ value |
| `!{LIBS}!` | Empty string; library linking is not implemented yet |
| `!{RUN_ARG}!` | `placeholder!` |

## Configuration format

`.nframe/proj.n` is XML with three top-level sections:

```xml
<proj>
  <projectName>MyProject</projectName>
  <cpp>/unk/</cpp>
  <dirs active="true">/def/</dirs>
  <gitignore active="true">/def/</gitignore>
  <mkfile active="true">/def/</mkfile>
  <compileflags active="true">/def/</compileflags>
  <nlibs />
</proj>
<npconfig>
  <cc_allowed>true</cc_allowed>
</npconfig>
<ndepconfig>
  <vs_solution>false</vs_solution>
  <dir_debug>false</dir_debug>
  <mdata_debug>false</mdata_debug>
  <force_sign>false</force_sign>
</ndepconfig>
```

Each NDep library is represented by a `<lib>` element inside `<nlibs>`. Its text is the library name, while `version` and `active` are XML attributes. A library is considered valid when both its name and version are known; an active library must also have `active="true"` when checked in active-only mode.

The configuration API provides:

- `config::ReadFile` to parse XML into `ConfigFile`, `Project`, `NpConfig`, and `NdepConfig` structures;
- `config::WriteDefaultFile` to create a default configuration;
- `config::ModifyField` to update an existing field;
- `config::GetLastErrorMessage` for configuration error text;
- `config::isLibValid` for NDep library validation.

## Generated project layout

```text
.
├── .nframe/
│   └── proj.n
├── data/
├── docs/
├── code/
│   ├── build/
│   ├── include/
│   ├── libs/
│   └── src/
├── Makefile
├── .gitignore
└── compile_flags.txt
```

The generated Makefile and compiler flags are template-driven. The current implementation always creates the standard directories during `exec`; the `active` values are stored and read as project metadata but are not yet used to selectively skip generation.

## Building

The supplied Makefile targets a Windows environment with `clang++`, C++20 support, and libraries installed through vcpkg at `C:/vcpkg/installed/x64-windows`.

```text
make
```

The default target builds `code/build/np.exe` from `code/src/*.cpp` and the bundled `code/libs/pugi/*.cpp`.

Additional Make targets:

- `make r` runs the existing executable;
- `make a` rebuilds the executable and then runs it.

The link options currently include OpenSSL (`libssl` and `libcrypto`) plus Windows networking/cryptography libraries (`ws2_32` and `crypt32`). The source shown in this repository does not currently expose a separate OpenSSL-facing feature, but these libraries remain part of the build configuration.

## Repository layout

```text
code/
├── include/
│   ├── cae.hpp       # Template import, keyword substitution, and file generation
│   ├── config.hpp    # XML configuration models and persistence API
│   ├── parse.hpp     # CLI command and flag parsing/dispatch
│   ├── prints.hpp    # Human-readable project/NDep detail formatting
│   └── statics.hpp   # Command, flag, keyword, and error registries
├── libs/pugi/        # Bundled pugixml implementation and headers
└── src/main.cpp      # Program entry point
Makefile              # Windows/clang++ build rules
compile_flags.txt     # C++ language-server/compiler flags
README.md             # Project documentation
```

## Current limitations

- This is an early-stage implementation; dependency management is represented in the configuration model but is not yet performed by the CLI.
- `fix` is only a placeholder.
- The `-cc=<value>` flag is recognized by the parser, but parsed flags are not currently applied to configuration or command behavior.
- The `LIBS` and `RUN_ARG` template substitutions are placeholders.
- Template imports use the NFramework template paths expected by the implementation (`/NFramework/.np/temps/...`), so template execution depends on those templates being available in the runtime environment.
- XML load and field-update failures are reported to stderr or as command output; configuration validation is still minimal.
