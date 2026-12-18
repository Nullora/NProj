# NProj (`np`)

C++20 CLI scaffolding tool that reads/writes XML project metadata in `.nframe/proj.n` (via bundled `pugixml`) and generates project files/folders from templates.

## Version Stability.
- Anything resembling x.x.x.US is unusable/unreliable.
- Current Version: 0.1.0.US
- 
## How AI is used in this project
* I only used AI to write this README, as you will be able to tell once you read it lol.
## Features & Functions

### CLI & Parsing (`code/include/parse.hpp`, `code/include/statics.hpp`)

* Commands: `init <name>`, `exec`, `setcpp <val>`, `setmkf <tpl>`, `setgig <tpl>`.
* Recognizes `-cc=<value>` in parsing (not yet wired into command behavior).
* Command, flag, keyword, and error registries live in `statics.hpp`.

### Config & XML (`code/include/config.hpp`, `code/libs/pugi/`)

* Models `ConfigFile`, `Project`, `NpConfig`, and `NdepConfig` around `.nframe/proj.n` (`<proj>`, `<npconfig>`, `<ndepconfig>`, `<nlibs>/<lib>`).
* `config::ReadFile` — parse XML into config structs.
* `config::WriteDefaultFile` — create `.nframe/proj.n` (fails if it already exists).
* `config::ModifyField` — update a single existing XML field.
* `config::GetLastErrorMessage` — fetch last config error text.
* `config::isLibValid` — validate library name/version (and `active="true"` in active-only checks).

### Template Execution (`code/include/cae.hpp`)

* Imports templates from `/NFramework/.np/temps/...` and generates `Makefile`, `.gitignore`, `compile_flags.txt`, plus `data/`, `docs/`, `code/build/`, `code/include/`, `code/src/`, and `code/libs/`.
* Keyword substitution (`!{...}!`): `!{PROJNAME}!`, `!{CPPSTD}!`, `!{LIBS}!` (empty placeholder), `!{RUN_ARG}!` (`placeholder!`).

### Output Formatting (`code/include/prints.hpp`)

* Helpers for printing project and NDep metadata.

## Usage & Build

```text
make              # builds code/build/np.exe (Windows clang++, C++20, vcpkg at C:/vcpkg/installed/x64-windows)
make r            # run np.exe
make a            # rebuild and run

# this example uses templates only found on my local machine. soon ill package them with the release. these specific arguments dont work yet.
mkdir MyProject
cd MyProject
code/build/np.exe init MyProject
code/build/np.exe setcpp 20 # set -std=c++20
code/build/np.exe setmkf clang # set makefile template to `clang`
code/build/np.exe setgig zed # set gitignore template to `zed`
code/build/np.exe exec # generate all the files with the past configs.
```

## Known Gaps

* `active` flags on template nodes don't skip generation yet; `exec` always creates the standard directories.
* Runtime requires `/NFramework/.np/temps/...` templates to exist; XML error handling is minimal.

## Next Goal
* On the first run, NP will download a preset `/NFramework/.np/temps/...`.
* `np update_temps` will redownload the preset `/NFramework/.np/temps/...` from github while keeping your custom presets available, ensuring every preset is up-to-date.
