# UPX GUI 1.0.41

## What is UPX GUI?

UPX GUI is a graphical interface for UPX — the Ultimate Packer for eXecutables — a free, open-source executable packer. UPX compresses executable files (programs, libraries and other supported formats) so they take up less disk space, while remaining fully runnable: a compressed file unpacks itself in memory when executed, with no change in behavior. UPX GUI brings UPX to a native Windows window: add files or folders, choose the action (Compress, Decompress, Test integrity or Query), tune the compression level, algorithm and advanced options, and follow progress and results in a grid — without typing commands. It runs on Windows 10/11 x64 and bundles the official UPX 5.2.1.

## Languages

To the right of About, the globe button opens a menu with the nine options and their flags. The current language appears checked. Switching does not require a restart and preserves sources, marks, results and options.

The Language key in config.ini and the JSON profiles use pt-BR, en-GB, es-ES, it-IT, de-DE, fr-FR, ru-RU, zh-CN or hi-IN. Flags and translations are embedded in the executable.

The translation covers labels, buttons, combos, advanced options, About, application messages, statuses in the grid and CSV headers. The log already recorded and the raw UPX output keep their original language. Controls provided by Windows in the file/folder pickers and system messages also depend on the languages installed on Windows.

During search/processing, the language button is temporarily disabled, like the other settings. It is released when the batch finishes or stops.

## How to use

1. Extract the whole ZIP and open `UPX_GUI.exe`.
2. Add one or several files and/or directories. You can also drag them onto the window.
3. Check the extensions in the read-only field. To change them, load a JSON profile with the desired `extensions` field, separated by semicolons. Example: `*.exe;*.dll;*.sys`. Use `*` to consider any extension, including files without an extension. The filter also applies to individually added files.
4. Check **Subdirectories** to walk the tree of each directory.
5. Click **List files**. Check or uncheck each candidate in the grid. Duplicate files are included only once; the application and the UPX in use are excluded from the list.
6. Select **Compress**, **Decompress**, **Test integrity** or **Query**.
7. Choose the compression settings, when applicable, and click **Start**.

After changing sources, extensions, subdirectories or the UPX path, click **List files** again. In the same list, you can compress, test and then decompress, changing only the action.

## Compression

| Group | Available selections |
|---|---|
| Level / strategy | Default, 1 to 9, Best, Brute, Ultra Brute |
| Algorithm | Automatic, LZMA, no LZMA, NRV2B, NRV2D, NRV2E |
| Filter | Automatic, all filters, no filter, Custom ID |
| Method search | `--all-methods` in advanced options |
| Icons | UPX default and values 0, 1, 2, 3 |
| Exports | Default, do not compress, compress |
| Resources | Default, do not compress, list of resources to preserve |
| PE relocations | Default, preserve, remove when allowed |
| Overlay | Default, copy, ignore file with overlay, remove |
| Other settings | Exactness, force compression, preserve date |
| Format-specific | Settings for DOS, DJGPP, Watcom, PlayStation and ELF |

**Default/Automatic** does not send the corresponding option. Unchecked boxes also do not send their parameter. The interface ignores the `UPX` environment variable, so it does not add hidden options to the displayed command.

Levels are alternatives: a single level/strategy is applied per operation. LZMA and other settings can be combined with the level, for example **Best + LZMA**. Brute, Ultra Brute and All methods accept **Automatic** or **No LZMA** in this interface, preserving their method search. Brute and Ultra Brute do not accept a fixed filter in the interface. Incompatible combinations are explained before processing.

Compression-only parameters are removed from the command when decompressing, testing or querying. On decompression, the overlay and date-preservation settings are respected. Format-specific options should only be enabled for the corresponding format; UPX reports unsupported options in the log.

## About --exact

`--exact` is a **compression** option: it requires that a later decompression recovers identical bytes. It is not a special decompression mode. UPX 5.2.1 rejects this option for Windows PE (usual EXE/DLL/SYS), as in `src/pefile.cpp` of the included source code. The interface explains this limitation and asks to uncheck **Exactness** before starting a batch containing PE, avoiding a sequence of errors. The option remains available for other supported formats and is not sent on the Decompress action. It cannot be combined with removing the overlay.

## Progress, results and log

The process uses an invisible pseudoconsole (ConPTY, when available on Windows 10 version 1809 or later) to get the progress bar that UPX normally hides when its output is redirected. If the pseudoconsole is not available, it uses `CREATE_NO_WINDOW` and conventional capture. No prompt window is shown.

- **Before / After:** real sizes on disk, in bytes, before and after the action.
- **Ratio (%):** after ÷ before × 100, including on decompression.
- **Compression (%):** `100 − Ratio`. **Decompression (%):** `Ratio − 100`, on the corresponding action. Example: 100 → 250 bytes gives Ratio 250% and Decompression 150%. The grid, sorting and CSV use the same formula. Test/Query normally produce Ratio 100% and Compression 0%; Before equal to zero produces a dash.
- **Format:** initially recognized from the PE/ELF header, when possible, and updated with the UPX identification, such as `win64/pe`.
- **Extension:** the file extension, for example `EXE`, `DLL` or `SYS` (without the dot).
- **Per-file progress:** fill of the UPX text bar and pass counters, when provided. The percentage printed beside the UPX bar is a ratio, so it is not interpreted as progress. Modes with several attempts may revise the pass count. The **UPX step** indicator shows the progress of the current step; it may restart.
- **Compression:** no time estimate; it waits for the real UPX indicators. **Decompression:** since 1.0.14, it uses a time estimate by size and calibration from the batch successes, identified as an estimate. Both bars keep progress without going backwards, and completion depends on the process ending.
- **Bars:** both blue, with the percentage centered. The upper one is the current file; the lower one is the batch. With a single file, the two values are equal.
- **Batch:** `(sum of the sizes of finished files + initial size of the current file × completed fraction of the current file) / sum of the initial sizes`. Sizes are fixed at the start of the batch. Files that fail also count as finished attempts; the summary distinguishes failures from successes. When an attempt ends, its progress is 100%, even on error. Stopping before the end preserves the partial total. If all files have zero size, the weight is divided equally by the number of files.

In the example of 100, 300, 50, 800 and 450 KB (total 1700 KB), the weights are 5.88%, 17.65%, 2.94%, 47.06% and 26.47%. As each one finishes, the accumulated total will be 5.88%, 23.53%, 26.47%, 73.53% and 100%. In the middle of a file, only the fraction of its weight corresponding to the progress indicated by UPX is added.

- **Log:** command, output, errors, backup and exit code. Repeated updates of the UPX bar are shown in the status, without flooding the log.

Click the desired header to sort, and again to reverse. Sorting preserves marks and file identification during processing; it does not change the sequence of a batch already started. File selection is blocked during execution. Missing values go to the end. The grid has horizontal scrolling and resizable columns.

**Export** writes the same columns and the visual order to CSV, or the log to TXT, both UTF-8. The log keeps approximately the last 1.2–1.5 million characters. At the end, a dialog shows the summary; it is also shown when the batch was interrupted.

## JSON profiles

Use **Save profile…** to record all compression options (including advanced ones), action, backup, subdirectories, extensions, language and theme. **Load profile…** applies a validated profile. If extensions/subdirectories change, list the files again before starting.

Profiles do not include selected files or the UPX path. They are not loaded automatically when the application opens. The JSON uses UTF-8, identifies itself as `UPX_GUI.profile` and has schema version 1. Writing uses a temporary file in the same folder before replacement; loading validates the whole document before changing the options. Invalid profiles or profiles larger than 256 KiB are rejected.

## Backup and interruption

Compression and decompression operations change the selected files in place. **Create backup before changing** comes checked. The backup is a copy made by the GUI before calling UPX, named `file.exe.upxgui.bak`, `file.exe.upxgui.bak.1` etc. Existing backups are never overwritten. If the copy fails, the file is not processed. Backups are left out of new searches, even with the `*` filter.

To restore a backup, close the program that uses the file and copy the backup over the original file. Decompressing and restoring a backup are different actions; the backup preserves the bytes from before the operation.

**Stop after current** prevents the next file from starting. The file in execution may take a while on Best/Brute/Ultra Brute. Closing the window during a batch requests the same stop and closes only after the current file. During a search, stopping keeps the candidates already found. ESC closes internal windows and does not close the main window.

## Supported files

Extensions are selection criteria, not a guarantee of support. UPX checks the content of each file. Unsupported formats, files already compressed, files with no compression gain, access errors and other refusals are recorded individually; the batch continues. Including `*.sys` allows selecting these files, but does not guarantee support for all Windows drivers.

The elevated GUI uses the Shell drag-and-drop path to receive files from Explorer without elevating Explorer. The application only allows the file-delivery and HDROP transfer messages for its windows. OLE remains available in non-elevated mode. Windows policies and file managers that only offer OLE drag may limit this workaround; the Add files/directory buttons remain available. Elevated drag still needs validation on real Windows in this package. Reference: [ChangeWindowMessageFilterEx (Microsoft)](https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-changewindowmessagefilterex).

Symbolic links and reparse points (including junctions) are not traversed, to avoid cycles and processing outside the selected sources. User permissions are respected; the application does not request elevation automatically.

## Settings

Preferences are stored in `%LOCALAPPDATA%\CaioFonseca\UPX_GUI`: `config.ini` stores the keep-settings preference, UPX path, language and list height; `last-settings.json` stores all selected options. JSON writing uses replacement via a temporary file, and loading validates the schema before applying the content. Temporarily incompatible combinations are preserved in the session; the validation to process is still done at start.

Unchecking **Keep settings** makes the next opening ignore the previous adjustments. **Restore defaults** applies the defaults immediately and, when persistence is active, writes those defaults. No manually saved JSON profile is changed. Sources and batch results are not part of the persisted settings.

## Building with Visual Studio 2022

Install the **Desktop development with C++** workload and run `Compilar_VS2022.cmd`. The script locates Visual Studio, loads the x64 environment and uses `/O1 /Gy /Gw /MT /OPT:REF /OPT:ICF`. The C++ runtime library is embedded. The result goes to `dist\UPX_GUI.exe`; UPX and existing settings are not removed.

You can also open the folder as a CMake project in Visual Studio or use:

```bat
cmake -S . -B build-cmake -G "Visual Studio 17 2022" -A x64
cmake --build build-cmake --config Release
```

The icon and manifest are embedded in the executable; they need no external files in the distribution. The provided binary was compiled with Zig/Clang 0.14.1 for Windows x64. The size may vary when recompiling with MSVC.

## Code and tests

- `src/main.cpp`: interface, search, backup, console-less execution, export and settings.
- `src/theme.hpp`: palette, control drawing and light/dark theme support.
- `src/i18n.hpp`, `src/translations.hpp` and `src/locales.tsv`: nine-language catalog and reversible status recognition.
- `src/csv.hpp`: strict reading of CSV reports.
- `tests/import_language_tests.cpp`: CSV and language persistence.
- `tools/generate_translations.py` and `tools/generate_flags.py`: regeneration of translations and flags (Pillow needed only to generate flags).
- `tests/i18n_tests.cpp`: catalog tests and preservation of UPX arguments across languages.
- `src/core.hpp`: arguments, extension filters, path escaping and statistics/progress interpretation.
- `tests/core_tests.cpp`: tests of these components.
- `src/progress.hpp`: terminal output interpretation and size-weighted progress.
- `src/profile.hpp`: JSON profile serialization and validation.
- `src/vendor/picojson.h`: embedded JSON library, license in `PICOJSON-LICENSE.txt`.
- `tests/update_tests.cpp`: tests of profiles, session settings, terminal, percentages and batch size weights.
- `VALIDACAO.md`: checks performed and limits.
- `third_party/upx-5.2.1-src.tar.xz`: source code corresponding to the distributed UPX, with its own licenses.

To run the core tests on Linux: `g++ -std=c++17 tests/core_tests.cpp -o core_tests && ./core_tests`. In a Windows developer prompt: `cl /std:c++17 /EHsc /utf-8 tests\core_tests.cpp /Fe:core_tests.exe` and `core_tests.exe`.

## UPX and licenses

UPX is an independent project. The UPX license files are in `UPX-licencas`. The source code corresponding to the engine is in `third_party`. To redistribute the engine, keep the documentation and comply with its license.

Official sources: [UPX](https://upx.github.io/), [release 5.2.1](https://github.com/upx/upx/releases/tag/v5.2.1), [UPX source code](https://github.com/upx/upx/tree/v5.2.1).

## Version history

## 1.0.41

The Perfis… button menu is now drawn according to the theme, like Marcar, Backups… and Menu contexto: in dark theme, dark background and light text, with the item under the mouse/keyboard in blue. It previously used the native Windows menu, which stayed light even with dark theme applied. The Stop execution menu had the same problem and was converted together (the gray items — Immediately and After current file — became disabled items of the themed menu).

## 1.0.40

Grid scrollbar dark in dark theme: the ListView keeps the DarkMode_Explorer theme (before, the theme was cleared, and the bar stayed light in classic style). Row colors still come from custom drawing and the header is still drawn by the app theme. The button is now called "Menu contexto" (before "Menu de contexto"); the width (137) does not change, since the new text is shorter.

## 1.0.39

Options band layout per the new mockup sent by Felipe (based on a screenshot of 1.0.38): the Level / strategy (188), Algorithm (169) and Filter (190) combos are wider and further right — Level at x=16, Algorithm at x=221, Filter at x=406; the button row now has Advanced options… (188), Perform backup at x=221, Backups… (190), Context menu (137, at x=611), Perfis… and UPX Help anchored to the right as before. Labels follow the combos.

## 1.0.38

Options band layout per the mockup: the Level / strategy, Algorithm and Filter combos are narrower (172, 165 and 178) and further left; the button row now has Advanced options… (172), Perform backup, Backups… (178), Context menu (149), Perfis… and UPX Help, with the last two anchored to the right as before. The backup checkbox is now called "Perform backup" (before "Create backup before changing"). Combo dropdowns open 310 wide, so long items (for example "Ultra Brute (--ultra-brute)" and "Custom ID (advanced)") are not cut off.

Advanced options window title bar dark in dark theme: the dark color is now applied when the window is created (before, only after it was shown, and Windows kept the white bar). Combo arrow buttons are now painted per theme in dark mode (before they stayed white), in the main window and in Advanced options.

## 1.0.37

Context menu becomes a split button (Alt+X): Add registers the UPX GUI menu in Explorer for .exe, .dll, .sys, .ocx, .cpl, .scr, .com, .acm and .ax; Remove deletes the registration. The unavailable option is grayed according to the real registration state, and the saved preference now reflects that state.

The Marcar, Backups… and Context menu menus are now drawn per theme: dark background and light text in dark theme, system colors in light theme, with the bar of the item under the mouse/keyboard in blue.

The Dark theme checkbox moves from the options row to beside the Add directory… button; Context menu takes its place in the options row.

Fixed the selection bar color of the Advanced options combos in dark theme.

## 1.0.33

Immediately uses only Alt+P, I: open Stop execution with Alt+P, release the keys and press I. Alt+X removed. Menu and hints updated.

## 1.0.32

Stop execution groups Immediately and After current file. Opens with Alt+P; release the keys and use I or A. Alt+X remains the direct access to immediate stop. After requesting a stop at the end of the file, you can reopen the menu and bring it forward to Immediately. Confirmation and recovery from the temporary copy remain the same as in the previous version.

The Marcar, Perfis…, Stop execution and Backups… buttons show an arrow on the right. Both the text and the arrow open the menu. Arrows adapted to both themes.

With only one marked file (or only one file in the list), only the overall bar appears; during processing, this mode stays fixed. With several marked files, the individual and overall bars appear.

Hovering over a row only shows the hint when needed; selection is still done by click or keyboard. Hover does not change selection or marking. Name, path and details hints are kept.

## 1.0.31

New Interrupt now button (Alt+X), beside the batch status. After confirmation, it ends the running UPX process, waits for its exit and cancels the remaining files. Stop after current (Alt+P) remains available.

For compression/decompression, a temporary copy of the original is prepared before starting UPX, even with Create backup unchecked. This adds a file copy and requires free space in the source directory. On interruption, the application tries to restore the original from that copy. If restoration fails (e.g. locked by another program), the original copy remains available and its full path is reported in the log/details. Interruption during preparation is applied before starting UPX, after finishing the copy in progress.

On success, the copy only becomes a permanent .UPX.bak backup if Create backup is checked; otherwise it is discarded. Previous backups are kept. Auxiliary files left by UPX itself after a forced termination are not removed automatically, to avoid deleting pre-existing files.

The interrupted file appears with Interrupted status (or Error if recovery fails), cancellation code 995, and does not count as success. The bar keeps the last known fraction, without artificially completing to 100%; remaining items stay Not started. Test and Query can also be interrupted; these actions do not need the recovery copy.

## 1.0.30

Fixed the initial jump to 50% when the first UPX step issued is 2/2 and starts with the bar empty: previous steps without issued progress are no longer credited as completed work. Consecutive steps continue contributing normally to the file progress.

Partial terminal updates do not combine a new step with the filled bar of the previous step. Reading also considers names with accents. On decompression, the estimate starts at the first sample after the process is created, without including the window/terminal preparation time.

The total remains weighted by input sizes; for a single file, total progress equals file progress. The 100% indication remains reserved for the end of processing.

## 1.0.29

With focus on the log, Ctrl+A selects all text. Ctrl+C copies the selection. The selection remains preserved as new messages arrive.

## 1.0.28

The delete-ALL confirmation shows selected files, files actually with backups and total backups found.

New backups: file.ext.UPX.bak, file.ext.1.UPX.bak etc. Restore, delete and count also recognize the old .bak/.N.bak backups. When choosing the most recent, the .UPX.bak family has priority over the old one; within each family, the highest numeric version is used.

Profiles: Alt+F, release the keys and press S to Save or C to Load. Dark theme: Ctrl+T. Test integrity moved to Ctrl+Shift+T to avoid a conflict. The old Alt+T no longer toggles the theme. Hints updated.

## 1.0.27

The Delete backups (ALL) confirmation shows the total existing backups of the marked files, in addition to the file count. Example: 3 + 2 = 5. Deletion uses the count made before confirming; backups that appear after the count do not enter this operation. Read failures are reported.

New shortcuts: Alt+O, Alt+T, Alt+F, Alt+A, Alt+D and F1 (described above). Details (output) column: the term output stays the same in the nine languages. About window with the application icon. Profiles and previous data are preserved.

Size-optimized build with link-time optimization (LTO/IPO). The delivered 1.0.27 executable is 898,560 bytes, versus 1,062,400 bytes for version 1.0.26 (15.42% reduction). For the same 1.0.27 code, the standard -Os build produced 1,068,544 bytes; -Oz with LTO produced 898,560 bytes (15.91% reduction). Values without additional UPX packing. In Visual Studio, the script uses /O1 /GL and /LTCG, keeping the static runtime. The size produced by MSVC may differ from the delivered executable (Clang/Zig).

## 1.0.26

Details (output) omits the upx: label and the file path before the message. The full log continues preserving the original UPX output.

Select the text in the log with the mouse and press Ctrl+C to copy. With focus on the log, Ctrl+C has priority over the Compress shortcut. The arrival of new messages preserves the selection; while dragging the mouse, the visual update stays pending until the button is released.

## 1.0.25

Alt+B opens Backups. With the menu open: R restores, A deletes only the most recent backup per marked item and T deletes ALL backups of those items. Use Alt+B, release the keys and press R/A/T. Ctrl+B still toggles Create backup before changing. Letters are the same in the nine languages.

Most recent follows the version sequence: highest numeric .N.bak suffix; without numbered versions, it uses .bak. Other files are not deleted.

The Details (output) column shows exit code, result and UPX error messages. The CSV report includes this detail and remains importable. Name, full path and details show the full text when hovering over a truncated cell. The Details column is after Full path.

## 1.0.24

Backup conditioned on success: prepares a temporary copy of the original before running UPX. Only exit code zero publishes the .bak file. Execution failure discards only this attempt's temporary copy, without deleting previous backups. Test/Query do not create backups. Problems discarding or publishing are reported in the log, with the path.

## 1.0.23

Fixed Difference (%) and Difference (bytes) columns, translated in the nine languages. Difference in bytes = After - Before; percentage = (After - Before) / Before × 100. Compression shows a negative reduction and decompression a positive expansion. Each row uses its own sizes; changing the action in the combo does not modify values or signs. CSV and sorting follow the same calculation.

## 1.0.22

New shortcuts: Alt+I import, Alt+R remove marked items, Alt+M Mark menu, Alt+K Backups menu and Alt+G clear log. Ctrl+B toggles backup; Ctrl+C/D/T/L select Compress/Decompress/Test/Query. They do not start the batch.

Translated hints for all controls with shortcuts, including previous shortcuts, in the Command (combination) format. Action combo shows the four shortcuts. Shortcuts respect disabled controls, modal dialogs and key-repeat prevention. In the main window, Ctrl+C has the requested function of selecting Compress; copying text remains available in the context menu.

## 1.0.21

Standardized totalizer: Processed bytes (success) in English and equivalent structure in the other languages. Single-line status, preventing overlap after deleting backups; log and dialog keep the full message. Side buttons aligned to the bottom of the list, including when adjusting the height; separator and extensions moved down per the mockup.

## 1.0.20

Layout per the mockup: Backups below Filter, UPX Help on the right, alignment of the source buttons with Restore defaults. Perfis… groups Save profile… and Load profile…; the separate load button was removed. Clear log with a vector trash icon, no visible caption, with a translated hint on hover. Text Restore backups in plural. Totalizers reorganized with success ratio, resulting bytes and requested percentages. Total ratio considers available final sizes and input sizes of items without a final result.

## 1.0.19

Base: project sent by the user; preserved GDI+ inclusion adjustments and layout. Backups… menu: restore and delete restricted to marked items, with confirmation, per-file log and success/failure summary. Disabled without marks or during processing. Restore: highest numeric suffix; complete copy prepared before deleting the destination, followed by replacement. Original backup kept. Delete removes only the corresponding .bak and .N.bak files. New totalizers: attempted/success/failure files, total bytes and percentages of processed bytes and reduction. Denominator: bytes of the whole batch; processed numerator: successes. Not started items do not count as failures. Unicode conversion without obsolete codecvt, limited copy in the export name and full build log.

## 1.0.18

Controls repositioned per the mockup: advanced options, backup, help and theme below the combos; settings and profiles on the right. Checkbox renamed to Dark theme. Totalizer separator changed to 148 hyphens.

## 1.0.17

In dark theme, a checked checkbox does not color the row blue; only selected (highlighted) rows get that background, as in light theme. Mark > Selected rows (Unmark) unmarks only the highlighted rows and preserves the other marks. Selected rows remains the first option. New globe sent in WebP embedded as PNG, with the same pixels and transparency, for reading by Windows GDI+.

## 1.0.16

Fixed combo geometry: the closed width no longer uses the expanded list width. The open list still allows long texts. Import… beside Export…; UPX Help moved to the top row to preserve command sizes. Batches with exactly one marked file show only the overall bar. The freed space enlarges the grid; with several files, the two bars return. The decision uses the files effectively included in the batch, not the total grid count. Globe image provided embedded directly in the executable. Proportional rendering by Windows GDI+, with no external image file. Backup: file.ext.bak. On collision, file.ext.1.bak, file.ext.2.bak etc., without overwriting existing backups.

## 1.0.15

**Import CSV…** (top row) loads the paths of reports exported by UPX GUI, in any of the nine languages. It replaces the grid with the valid files, without expanding folders or applying the extension filter. Duplicates, missing files, directories/links and the application/engine executables in use are ignored and counted. Invalid CSV or CSV without valid files keeps the previous grid.

Sizes and formats are read from disk. Recognized statuses from the report are preserved for marking by result; old percentages and final sizes are not reused. All imported items start checked. A new listing returns to using the application sources.

Mark menu: Selected rows remains first; it includes Compressed, Decompressed, Test OK, Queried, In queue and Not started. In English, the button is now **Mark**. Marked or selected rows keep a blue background and white text in dark mode, including during processing and without focus.

Single language button (globe), to the right of About, with native names, flags and the current language checked. Languages: Português-BR, English, Español, Italiano, Deutsch, Français, Русский, 简体中文 and हिन्दी. Language persisted in settings and JSON profiles. Previous PT/EN profiles remain compatible. Shortcuts keep the same letters in all languages. Interface translations are embedded; raw output/help from the UPX executable and technical messages from libraries remain in the source language. Native buttons of Windows dialogs depend on the languages installed on the system.

## 1.0.14

Mark > Selected rows marks the highlighted rows, preserving the other marks (Ctrl/click and Shift/click select several rows). Readme.txt included in the root and next to the executable, with instructions and shortcuts. Only on decompression, time-estimated progress by input size and calibrated by the duration of the batch successes. First file uses an initial hypothesis of 16 MiB/s and 0.2 s of startup. Progress is explicitly estimated, limited to 99% before completion; it is not a percentage reported by UPX. The total bar remains weighted by input sizes, including the estimated fraction of the current file. Compression continues using the UPX output.

## 1.0.13

Fixed shortcuts in Portuguese and English: Alt+C (Clear list), Alt+L (List files), Alt+S (Start), Alt+P (Stop after current), Alt+E (Export). Shortcuts respect disabled buttons and blocking by internal windows. Holding the key does not repeat the command. Fixed the contrast of the selection controls after changing language in dark mode: full repaint after changing the text and reapplying the theme when the translation finishes.

## 1.0.12

List files shows a centered window with animation and blocks interaction with the main window until it finishes. The search remains in the background; the block is also released on error. Focus outline of checkboxes in dark theme limited to the text, with corrected vertical alignment. Text updated to UPX Step (General).

## 1.0.11

Load profile preserves the current list, marks and Start availability. Profile extensions and subdirectories are used in the next listing requested by the user. A list already pending before loading remains pending.

## 1.0.10

Fixed the Mark button: size 86 × 29 and position between Stop after current and Remove, without overlap. An incorrect argument in the control creation displaced its coordinates and dimensions.

## 1.0.9

**Remove** takes the marked items out of the grid; it does not delete files from disk or change sources. Items may reappear when listing the sources again. Restore defaults keeps the list and Start availability state. The default extension/subdirectory options apply to the next listing. Compression/Decompression column sized by the longest text, in the current language. Output in Consolas; totalizers aligned with dots and a 160-hyphen separator. Decompression: numeric bar filled by the proportion of the size observed in the temporary file relative to the original size queried with UPX -l. The query and observation are read-only. UPX remains responsible for all file changes. While UPX works in memory and has not yet written data, the percentage may stay still. Small files may go directly from 0% to 100%. If the original or temporary size is not accessible, it stays at 0% until completion; it does not invent percentages by time. The measure is of the written output, not of the decompressor's internal work. Progress limited to 99% before the process ends; when the attempt ends, 100% with success/failure in the status. The total weights each fraction by the input file size; with a single file, the bars coincide.

---

## Português

## O que é o UPX GUI?

UPX GUI é uma interface gráfica para o UPX — o Ultimate Packer for eXecutables —, um compactador de executáveis gratuito e de código aberto. O UPX comprime arquivos executáveis (programas, bibliotecas e outros formatos suportados) para que ocupem menos espaço em disco, continuando totalmente executáveis: o arquivo comprimido se descompacta sozinho na memória ao ser executado, sem mudança de comportamento. O UPX GUI traz o UPX para uma janela nativa do Windows: adicione arquivos ou pastas, escolha a ação (Comprimir, Descomprimir, Testar integridade ou Consultar), ajuste nível de compressão, algoritmo e opções avançadas, e acompanhe o progresso e os resultados numa grade — sem digitar comandos. Roda em Windows 10/11 x64 e acompanha o UPX oficial 5.2.1.

## Idiomas

À direita de Sobre, o botão de globo abre um menu com as nove opções e suas bandeiras. O idioma atual aparece marcado. A troca não exige reiniciar e preserva origens, marcações, resultados e opções.

A chave Idioma do config.ini e os perfis JSON usam pt-BR, en-GB, es-ES, it-IT, de-DE, fr-FR, ru-RU, zh-CN ou hi-IN. Bandeiras e traduções estão incorporadas no executável.

A tradução cobre rótulos, botões, combos, opções avançadas, Sobre, mensagens da aplicação, status existentes na grade e cabeçalhos CSV. O log já registrado e a saída bruta do UPX mantêm seu idioma original. Controles fornecidos pelo Windows nos seletores de arquivos/pastas e mensagens do sistema também dependem dos idiomas instalados no Windows.

Durante busca/processamento, o botão de idioma fica temporariamente desabilitado, assim como as outras configurações. É liberado ao concluir ou parar o lote.

## Como usar

1. Extraia todo o ZIP e abra `UPX_GUI.exe`.
2. Adicione um ou vários arquivos e/ou diretórios. Também é possível arrastá-los para a janela.
3. Confira as extensões no campo somente leitura. Para alterá-las, carregue um perfil JSON com o campo `extensions` desejado, separado por ponto e vírgula. Exemplo: `*.exe;*.dll;*.sys`. Use `*` para considerar qualquer extensão, inclusive arquivos sem extensão. O filtro vale também para arquivos adicionados individualmente.
4. Marque **Subdiretórios** para percorrer a árvore de cada diretório.
5. Clique em **Listar arquivos**. Marque ou desmarque cada candidato na grade. Arquivos repetidos são incluídos uma única vez; a aplicação e o UPX em uso são excluídos da lista.
6. Selecione **Comprimir**, **Descomprimir**, **Testar integridade** ou **Consultar**.
7. Escolha os ajustes de compressão, quando aplicável, e clique em **Iniciar**.

Depois de alterar origens, extensões, subdiretórios ou o caminho do UPX, clique novamente em **Listar arquivos**. Na mesma lista, você pode comprimir, testar e depois descomprimir, trocando apenas a ação.

## Compressão

| Grupo | Seleções disponíveis |
|---|---|
| Nível / estratégia | Padrão, 1 a 9, Best, Brute, Ultra Brute |
| Algoritmo | Automático, LZMA, sem LZMA, NRV2B, NRV2D, NRV2E |
| Filtro | Automático, todos os filtros, sem filtro, ID personalizado |
| Pesquisa de métodos | `--all-methods` nas opções avançadas |
| Ícones | Padrão do UPX e valores 0, 1, 2, 3 |
| Exportações | Padrão, não comprimir, comprimir |
| Recursos | Padrão, não comprimir, lista de recursos a preservar |
| Relocações PE | Padrão, preservar, remover quando permitido |
| Overlay | Padrão, copiar, ignorar arquivo com overlay, remover |
| Outros ajustes | Exatidão, forçar compressão, preservação de data |
| Formatos específicos | Ajustes para DOS, DJGPP, Watcom, PlayStation e ELF |

**Padrão/Automático** não envia a opção correspondente. As caixas desmarcadas também não enviam o respectivo parâmetro. A interface ignora a variável de ambiente `UPX`, para que ela não acrescente opções ocultas ao comando mostrado.

Os níveis são alternativas: um único nível/estratégia é aplicado por operação. LZMA e outros ajustes podem ser combinados com o nível, por exemplo **Best + LZMA**. Brute, Ultra Brute e Todos os métodos aceitam **Automático** ou **Sem LZMA** nesta interface, preservando sua pesquisa de métodos. Brute e Ultra Brute não aceitam um filtro fixo na interface. As combinações incompatíveis são explicadas antes do processamento.

Os parâmetros exclusivos de compressão são retirados do comando ao descomprimir, testar ou consultar. Na descompressão, os ajustes de overlay e preservação de data são respeitados. As opções específicas de outros formatos só devem ser ativadas para o formato correspondente; o UPX informa no log as opções não suportadas.

## Sobre --exact

`--exact` é uma opção de **compressão**: exige que a posterior descompressão recupere bytes idênticos. Não é um modo especial de descompressão. O UPX 5.2.1 rejeita essa opção para Windows PE (EXE/DLL/SYS usuais), conforme `src/pefile.cpp` do código-fonte incluído. A interface explica essa limitação e pede para desmarcar **Exatidão** antes de iniciar um lote que contenha PE, evitando uma sequência de erros. A opção continua disponível para outros formatos suportados e não é enviada na ação Descomprimir. Não é combinável com remover overlay.

## Progresso, resultados e log

O processo usa um pseudoconsole invisível (ConPTY, quando disponível no Windows 10 versão 1809 ou posterior) para obter a barra de progresso que o UPX normalmente oculta quando sua saída é redirecionada. Se o pseudoconsole não estiver disponível, usa `CREATE_NO_WINDOW` e captura convencional. Nenhuma janela de prompt é mostrada.

- **Antes / Depois:** tamanhos reais no disco, em bytes, antes e depois da ação.
- **Ratio (%):** depois ÷ antes × 100, inclusive na descompressão.
- **Compressão (%):** `100 − Ratio`. **Descompressão (%):** `Ratio − 100`, na ação correspondente. Exemplo: 100 → 250 bytes resulta em Ratio 250% e Descompressão 150%. A grade, a ordenação e o CSV usam a mesma fórmula. Testar/Consultar normalmente produz Ratio 100% e Compressão 0%; Antes igual a zero produz um travessão.
- **Formato:** inicialmente reconhecido pelo cabeçalho PE/ELF, quando possível, e atualizado com a identificação do UPX, como `win64/pe`.
- **Extensão:** extensão do arquivo, por exemplo `EXE`, `DLL` ou `SYS` (sem o ponto).
- **Progresso por arquivo:** preenchimento da barra textual do UPX e contadores de passagem, quando fornecidos. O percentual impresso ao lado da barra do UPX é um ratio, por isso não é interpretado como progresso. Modos com várias tentativas podem rever o número de passagens. O indicador **Etapa UPX** apresenta o avanço da etapa atual; ele pode reiniciar.
- **Compressão:** sem estimativa temporal; aguarda os indicadores reais do UPX. **Descompressão:** desde 1.0.14, usa tempo estimado por tamanho e calibração pelos sucessos do lote, identificado como estimado. Ambas as barras mantêm o avanço sem retrocessos e a conclusão depende do encerramento do processo.
- **Barras:** ambas azuis, com percentual centralizado. A superior corresponde ao arquivo atual; a inferior ao lote. Com um arquivo, os valores das duas são iguais.
- **Lote:** `(soma dos tamanhos dos arquivos encerrados + tamanho inicial do atual × fração concluída do atual) / soma dos tamanhos iniciais`. Tamanhos são fixados no início do lote. Arquivos que falham também contam como tentativas encerradas; o resumo distingue falhas de sucessos. Ao encerrar uma tentativa, o progresso dela é 100%, mesmo em caso de erro. Parar antes do fim conserva o total parcial. Se todos os arquivos tiverem tamanho zero, o peso é dividido igualmente pelo número de arquivos.

No exemplo de 100, 300, 50, 800 e 450 KB (total 1700 KB), os pesos são 5,88%, 17,65%, 2,94%, 47,06% e 26,47%. Ao terminar cada um, o total acumulado será 5,88%, 23,53%, 26,47%, 73,53% e 100%. No meio de um arquivo, soma-se apenas a fração de seu peso correspondente ao avanço indicado pelo UPX.

- **Log:** comando, saída, erros, backup e código de saída. As atualizações repetidas da barra do UPX são mostradas no status, sem inundar o log.

Clique no cabeçalho desejado para ordenar, e novamente para inverter. A ordenação preserva as marcações e a identificação dos arquivos durante o processamento; não altera a sequência do lote já iniciado. A seleção de arquivos fica bloqueada durante a execução. Valores ausentes ficam ao final. A grade tem rolagem horizontal e colunas redimensionáveis.

**Exportar** grava as mesmas colunas e a ordem visual em CSV, ou o log em TXT, ambos UTF-8. O log mantém aproximadamente os últimos 1,2–1,5 milhões de caracteres. Ao final, um diálogo apresenta o resumo; também é exibido quando o lote foi interrompido.

## Perfis JSON

Use **Salvar perfil…** para gravar todas as opções de compressão (inclusive avançadas), ação, backup, subdiretórios, extensões, idioma e tema. **Carregar perfil…** aplica um perfil validado. Se extensões/subdiretórios mudarem, liste os arquivos novamente antes de iniciar.

Os perfis não incluem arquivos selecionados nem o caminho do UPX. Não são carregados automaticamente ao abrir a aplicação. O JSON usa UTF-8, identifica-se como `UPX_GUI.profile` e possui versão de esquema 1. A gravação usa arquivo temporário na mesma pasta antes da substituição; a carga valida o documento completo antes de alterar as opções. Perfis inválidos ou maiores que 256 KiB são rejeitados.

## Backup e interrupção

As operações de compressão e descompressão alteram os arquivos selecionados no próprio local. **Criar backup antes de alterar** vem marcado. O backup é uma cópia feita pela GUI antes de chamar o UPX, com nomes `arquivo.exe.upxgui.bak`, `arquivo.exe.upxgui.bak.1` etc. Backups existentes nunca são substituídos. Se a cópia falhar, o arquivo não é processado. Backups ficam de fora de novas buscas, mesmo com filtro `*`.

Para restaurar um backup, feche o programa que usa o arquivo e copie o backup sobre o arquivo original. Descomprimir e restaurar backup são ações diferentes; o backup conserva os bytes anteriores à operação.

**Parar após atual** impede o início do próximo arquivo. O arquivo em execução pode demorar em Best/Brute/Ultra Brute. Fechar a janela durante o lote solicita a mesma parada e fecha somente depois do arquivo atual. Durante uma busca, a parada conserva os candidatos já encontrados. ESC fecha as janelas internas e não fecha a janela principal.

## Arquivos suportados

As extensões são critérios de seleção, não uma garantia de suporte. O UPX verifica o conteúdo de cada arquivo. Formatos não suportados, arquivos já comprimidos, arquivos sem ganho de compressão, erros de acesso e outras recusas são registrados individualmente; o lote continua. A inclusão de `*.sys` permite selecionar esses arquivos, mas não garante suporte a todos os drivers Windows.

A GUI elevada usa o caminho Shell de arrastar/soltar para receber arquivos do Explorer sem elevar o Explorer. A aplicação libera apenas as mensagens de entrega de arquivos e transferência do HDROP para suas janelas. OLE continua disponível no modo não elevado. Políticas do Windows e gerenciadores de arquivos que só ofereçam arraste OLE podem limitar esse contorno; os botões Adicionar arquivos/diretório continuam disponíveis. O arraste elevado ainda precisa de validação em Windows real neste pacote. Referência: [ChangeWindowMessageFilterEx (Microsoft)](https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-changewindowmessagefilterex).

Links simbólicos e pontos de nova análise (incluindo junções) não são percorridos, para evitar ciclos e processamento fora das origens selecionadas. As permissões do usuário são respeitadas; a aplicação não pede elevação automaticamente.

## Configurações

As preferências ficam em `%LOCALAPPDATA%\CaioFonseca\UPX_GUI`: `config.ini` guarda a preferência de manter configurações, caminho do UPX, idioma e altura da lista; `last-settings.json` guarda todas as opções selecionadas. A gravação JSON usa substituição por arquivo temporário e a carga valida o esquema antes de aplicar o conteúdo. Combinações temporariamente incompatíveis são preservadas na sessão; a validação para processar continua sendo feita ao iniciar.

Desmarcar **Manter configurações** faz a próxima abertura ignorar os ajustes anteriores. **Restaurar padrões** aplica os padrões imediatamente e, quando a persistência está ativa, grava esses padrões. Nenhum perfil JSON salvo manualmente é alterado. As origens e os resultados do lote não fazem parte das configurações persistidas.

## Compilar no Visual Studio 2022

Instale a carga **Desenvolvimento para desktop com C++** e execute `Compilar_VS2022.cmd`. O script localiza o Visual Studio, carrega o ambiente x64 e usa `/O1 /Gy /Gw /MT /OPT:REF /OPT:ICF`. A biblioteca de execução C++ fica incorporada. O resultado vai para `dist\UPX_GUI.exe`; o UPX e as configurações existentes não são excluídos.

Também é possível abrir a pasta como projeto CMake no Visual Studio ou usar:

```bat
cmake -S . -B build-cmake -G "Visual Studio 17 2022" -A x64
cmake --build build-cmake --config Release
```

O ícone e o manifesto estão incorporados ao executável; não precisam de arquivos externos na distribuição. O binário fornecido foi compilado com Zig/Clang 0.14.1 para Windows x64. O tamanho pode variar ao recompilar com MSVC.

## Código e testes

- `src/main.cpp`: interface, busca, backup, execução sem console, exportação e configurações.
- `src/theme.hpp`: paleta, desenho de controles e suporte aos temas claro/escuro.
- `src/i18n.hpp`, `src/translations.hpp` e `src/locales.tsv`: catálogo dos nove idiomas e reconhecimento reversível dos status.
- `src/csv.hpp`: leitura estrita dos relatórios CSV.
- `tests/import_language_tests.cpp`: CSV e persistência de idiomas.
- `tools/generate_translations.py` e `tools/generate_flags.py`: regeneração das traduções e bandeiras (Pillow necessário apenas para gerar bandeiras).
- `tests/i18n_tests.cpp`: testes do catálogo e preservação dos argumentos UPX entre idiomas.
- `src/core.hpp`: argumentos, filtros de extensões, escape de caminhos e interpretação de estatísticas/progresso.
- `tests/core_tests.cpp`: testes desses componentes.
- `src/progress.hpp`: interpretação da saída de terminal e progresso ponderado pelos tamanhos.
- `src/profile.hpp`: serialização e validação de perfis JSON.
- `src/vendor/picojson.h`: biblioteca JSON incorporada, licença em `PICOJSON-LICENSE.txt`.
- `tests/update_tests.cpp`: testes de perfis, configurações de sessão, terminal, percentuais e pesos proporcionais do lote.
- `VALIDACAO.md`: verificações realizadas e limites.
- `third_party/upx-5.2.1-src.tar.xz`: código-fonte correspondente ao UPX distribuído, com suas próprias licenças.

Para executar os testes de núcleo em Linux: `g++ -std=c++17 tests/core_tests.cpp -o core_tests && ./core_tests`. Em um prompt de desenvolvedor Windows: `cl /std:c++17 /EHsc /utf-8 tests\core_tests.cpp /Fe:core_tests.exe` e `core_tests.exe`.

## UPX e licenças

UPX é um projeto independente. Os arquivos de licença do UPX estão na pasta `UPX-licencas`. O código correspondente ao motor está em `third_party`. Para redistribuir o motor, mantenha a documentação e cumpra sua licença.

Fontes oficiais: [UPX](https://upx.github.io/), [release 5.2.1](https://github.com/upx/upx/releases/tag/v5.2.1), [código do UPX](https://github.com/upx/upx/tree/v5.2.1).

## Histórico de versões

## 1.0.41

Menu do botão Perfis… passa a ser desenhado conforme o tema, como os de Marcar, Backups… e Menu contexto: no tema escuro, fundo escuro e texto claro, com o item sob o mouse/teclado em azul. Antes ele usava o menu nativo do Windows, que ficava claro mesmo com o tema escuro aplicado. O menu Parar execução tinha o mesmo problema e foi convertido junto (os itens cinza — Imediatamente e Após arquivo atual — passam a ser itens desativados do menu temático).

## 1.0.40

Barra de rolagem da grid dos arquivos escura no tema escuro: a ListView passa a manter o tema DarkMode_Explorer (antes o tema era limpo, e a barra ficava clara no estilo clássico). As cores das linhas continuam vindo do desenho customizado e o cabeçalho continua desenhado pelo tema do app. O botão passa a se chamar "Menu contexto" (antes "Menu de contexto"); a largura (137) não muda, pois o texto novo é mais curto.

## 1.0.39

Layout da faixa de opções conforme o novo mockup enviado por Felipe (baseado no print da 1.0.38): os combos Nível / estratégia (188), Algoritmo (169) e Filtro (190) ficam mais largos e mais à direita — Nível em x=16, Algoritmo em x=221, Filtro em x=406; a linha de botões passa a ter Opções avançadas… (188), Realizar backup em x=221, Backups… (190), Menu de contexto (137, em x=611), Perfis… e Ajuda UPX ancorados à direita como antes. Os rótulos acompanham os combos.

## 1.0.38

Layout da faixa de opções conforme o mockup: os combos Nível / estratégia, Algoritmo e Filtro ficam mais estreitos (172, 165 e 178) e mais à esquerda; a linha de botões passa a ter Opções avançadas… (172), Realizar backup, Backups… (178), Menu de contexto (149), Perfis… e Ajuda UPX, com os dois últimos ancorados à direita como antes. O checkbox de backup passa a se chamar "Realizar backup" (antes "Criar backup antes de alterar"). Os dropdowns dos combos abrem com 310 de largura, para os itens longos (por exemplo "Ultra Brute (--ultra-brute)" e "ID personalizado (avançado)") não serem cortados.

Barra de título da janela Opções avançadas no tema escuro: a cor escura agora é aplicada na criação da janela (antes, só depois de exibida, e o Windows mantinha a barra branca). Os botões de seta dos combos passam a ser pintados conforme o tema no escuro (antes ficavam brancos), na janela principal e em Opções avançadas.

## 1.0.37

Menu de contexto vira botão com seta (Alt+X): Adicionar registra o menu UPX GUI no Explorer para .exe, .dll, .sys, .ocx, .cpl, .scr, .com, .acm e .ax; Remover apaga o registro. A opção indisponível fica cinza conforme o estado real do registro, e a preferência salva passa a refletir esse estado.

Os menus Marcar, Backups… e Menu de contexto passam a ser desenhados conforme o tema: fundo escuro e texto claro no tema escuro, cores do sistema no tema claro, com a barra do item sob o mouse/teclado em azul.

O checkbox Tema escuro sai da linha das opções e passa para o lado do botão Adicionar diretório…; Menu de contexto ocupa o lugar dele na linha das opções.

Corrigida a cor da barra de seleção dos combos da janela Opções avançadas no tema escuro.

## 1.0.33

Imediatamente: apenas Alt+P, I. Acesso direto por Alt+X removido.

## 1.0.32

Menu Parar execução (Alt+P, I/A), setas nos botões com menu, barra única para um arquivo marcado e correção da seleção por hover na grid. Alt+X preservado para interrupção imediata.

## 1.0.31

Interromper agora (Alt+X), com confirmação, encerra o UPX atual e cancela o restante do lote. Em operações que alteram arquivos, usa cópia temporária para recuperação mesmo com backup desmarcado. Falhas de restauração preservam a cópia e reportam o caminho. Parar após atual (Alt+P) preservado.

## 1.0.30

Correção do salto inicial para 50% em etapas UPX omitidas; proteção contra quadros parciais do terminal e exclusão da preparação do processo da estimativa de descompressão. Total por tamanho preservado.

## 1.0.29

Ctrl+A seleciona todo o texto quando o foco está no log; Ctrl+C copia a seleção.

## 1.0.28

Contagem de arquivos com backups dentre os marcados; novos backups .UPX.bak com suporte aos antigos; Perfis com Alt+F, S/C; Tema escuro Ctrl+T e Testar Ctrl+Shift+T.

## 1.0.27

Contagem de backups na confirmação de exclusão de TODOS; atalhos Alt+O/T/F/A/D e F1; coluna Detalhes (output), com output igual nos nove idiomas; ícone na janela Sobre e compilação otimizada para tamanho com LTO/IPO.

## 1.0.26

Detalhe sem prefixo UPX/caminho. Seleção do log preservada durante atualizações; Ctrl+C copia quando o log está em foco.

## 1.0.25

Backups: Alt+B; menu R (restaurar), A (apagar mais recente), T (apagar todos). Nova coluna Detalhe (output), exportação/importação CSV e hints para células truncadas de nome, caminho e detalhe.

## 1.0.24

- Backup original preparado em arquivo temporário; publicado como .bak apenas após sucesso do UPX. Falhas descartam a cópia desta tentativa e preservam backups anteriores.
- Menu Marcar com letras de acesso únicas e combinações indicadas ao lado de cada opção: Alt+M, seguido de L/D/T/E/I/N/C/S/O/U/F/A.
- Letras estáveis nos nove idiomas; iniciais priorizadas quando não há colisão.

## 1.0.23

- Colunas fixas Diferença (%) e Diferença (bytes), traduzidas nos nove idiomas.
- Diferença em bytes = Depois - Antes; percentual = (Depois - Antes) / Antes x 100. Compressão apresenta redução negativa e descompressão expansão positiva.
- Cada linha usa seus tamanhos próprios; trocar a ação no combo não modifica valores nem sinais. CSV e ordenação seguem o mesmo cálculo.

## 1.0.22

- Novos atalhos: Alt+I importar, Alt+R remover itens marcados, Alt+M menu Marcar, Alt+K menu Backups e Alt+G limpar log.
- Ctrl+B alterna backup; Ctrl+C/D/T/L selecionam Comprimir/Descomprimir/Testar/Consultar. Não iniciam o lote.
- Dicas traduzidas para todos os controles com atalhos, incluindo os atalhos anteriores, no formato Comando (combinação). Combo Ação mostra os quatro atalhos.
- Atalhos respeitam controles desabilitados, diálogos modais e prevenção de repetição da tecla. Na janela principal, Ctrl+C tem a função solicitada de selecionar Comprimir; copiar texto continua disponível no menu de contexto.

## 1.0.21

- Padronização do totalizador: Processed bytes (success) em inglês e estrutura equivalente nos demais idiomas.
- Status em linha única, impedindo sobreposição após exclusão de backups; log e diálogo mantêm mensagem completa.
- Botões laterais alinhados à base da lista, inclusive ao ajustar a altura; separador e extensões deslocados para baixo conforme mockup.

## 1.0.20

- Layout conforme mockup: Backups abaixo de Filtro, Ajuda UPX à direita, alinhamento dos botões de origem com Restaurar padrões.
- Perfis… reúne Salvar perfil… e Carregar perfil…; removido o botão separado de carregar.
- Limpar log com ícone vetorial de lixeira, sem legenda visível, com dica traduzida ao passar o mouse.
- Texto Restaurar backups no plural.
- Totalizadores reorganizados com razão de sucesso, bytes resultantes e percentuais solicitados. Ratio total considera tamanhos finais disponíveis e tamanhos de entrada dos itens sem resultado final.

## 1.0.19

- Base: projeto enviado pelo usuário; preservados ajustes de inclusão GDI+ e layout.
- Menu Backups…: restauração e exclusão restritas aos itens marcados, com confirmação, log por arquivo e resumo sucesso/falha. Desabilitado sem marcações ou durante processamento.
- Restauração: maior sufixo numérico; cópia completa preparada antes de excluir o destino, seguida da reposição. Backup original mantido. Exclusão remove somente .bak e .N.bak correspondentes.
- Novos totalizadores: arquivos tentados/sucesso/falha, bytes total e percentuais de bytes processados e redução. Denominador: bytes do lote inteiro; numerador processado: sucessos. Não iniciados não contam como falhas.
- Conversão Unicode sem codecvt obsoleto, cópia limitada no nome de exportação e log completo da compilação.

## 1.0.18

- Controles reposicionados conforme o mockup: opções avançadas, backup, ajuda e tema abaixo dos combos; configurações e perfis à direita.
- Checkbox renomeado para Tema escuro.
- Separador dos totalizadores alterado para 148 hífens.

## 1.0.17

- No tema escuro, checkbox marcado não colore a linha de azul; somente as linhas selecionadas (realçadas) recebem esse fundo, como no tema claro.
- Marcar > Linhas selecionadas (Desmarcar) desmarca somente as linhas realçadas e preserva as demais marcações. Linhas selecionadas permanece como primeira opção.
- Novo globo enviado em WebP incorporado como PNG, com os mesmos pixels e transparência, para leitura pelo GDI+ do Windows.

## 1.0.16

- Corrigida a geometria dos combos: a largura fechada não usa mais a largura expandida da lista. A lista aberta continua permitindo textos longos.
- Importar… ao lado de Exportar…; Ajuda UPX foi para a linha superior para preservar os tamanhos dos comandos.
- Lotes com exatamente um arquivo marcado mostram somente a barra geral. O espaço liberado amplia a grid; em lotes com vários arquivos voltam as duas barras. A decisão usa os arquivos efetivamente incluídos no lote, não a quantidade total da grid.
- Imagem de globo fornecida incorporada diretamente no executável. Renderização proporcional por GDI+ do Windows, sem arquivo de imagem externo.
- Backup: arquivo.ext.bak. Havendo colisão, arquivo.ext.1.bak, arquivo.ext.2.bak etc., sem sobrescrever backups existentes.

## 1.0.15

- **Importar CSV…** (linha superior) carrega os caminhos dos relatórios exportados pelo UPX GUI, em qualquer um dos nove idiomas. Substitui a grid pelos arquivos válidos, sem expandir pastas nem aplicar filtro de extensão. Duplicados, ausentes, diretórios/links e executáveis da própria aplicação/motor em uso são ignorados e contabilizados. CSV inválido ou sem arquivos válidos mantém a grid anterior.
- Os tamanhos e formatos são consultados no disco. Status reconhecidos do relatório são preservados para marcar por resultado; percentuais e tamanhos finais antigos não são reutilizados. Todos os itens importados começam marcados. Uma nova listagem volta a usar as origens da aplicação.
- Menu Marcar: Linhas selecionadas permanece em primeiro; inclui Comprimido, Descomprimido, Teste OK, Consultado, Na fila e Não iniciado. Em inglês, o botão passa a **Mark**.
- Linhas marcadas ou selecionadas mantêm fundo azul e texto branco no modo escuro, inclusive durante processamento e sem foco.
- Botão único de idioma (globo), à direita de Sobre, com nomes nativos, bandeiras e idioma atual marcado. Idiomas: Português-BR, English, Español, Italiano, Deutsch, Français, Русский, 简体中文 e हिन्दी.
- Idioma persistido nas configurações e perfis JSON. Perfis anteriores PT/EN continuam compatíveis. Os atalhos mantêm as mesmas letras em todos os idiomas.
- Traduções da interface incorporadas; saída bruta/ajuda do executável UPX e mensagens técnicas de bibliotecas continuam no idioma de origem. Botões nativos de diálogos do Windows dependem dos idiomas instalados no sistema.

## 1.0.14

- Marcar > Linhas selecionadas marca as linhas realçadas, preservando as outras marcações (Ctrl/clique e Shift/clique selecionam várias linhas).
- Readme.txt incluído na raiz e junto ao executável, com instruções e atalhos.
- Apenas na descompressão, progresso temporal estimado pelo tamanho de entrada e calibrado pela duração dos sucessos do lote. Primeiro arquivo usa hipótese inicial de 16 MiB/s e 0,2 s de inicialização. O avanço é explicitamente estimado, limitado a 99% antes da conclusão; não é um percentual informado pelo UPX.
- A barra total continua ponderada pelos tamanhos de entrada, incluindo a fração estimada do arquivo atual. Compressão continua usando a saída do UPX.

## 1.0.13

- Atalhos fixos em Português e Inglês: Alt+C (Limpar lista), Alt+L (Listar arquivos), Alt+S (Iniciar), Alt+P (Parar após atual), Alt+E (Exportar).
- Atalhos respeitam os botões desabilitados e o bloqueio por janelas internas. Manter a tecla pressionada não repete o comando.
- Corrigido o contraste dos controles de seleção após trocar o idioma no modo escuro: repintura completa após alterar o texto e reaplicação do tema ao finalizar a tradução.

## 1.0.12

- Listar arquivos exibe uma janela centralizada com animação e bloqueia a interação com a janela principal até finalizar. A busca permanece em segundo plano; o bloqueio também é liberado em caso de erro.
- Contorno de foco dos checkboxes no tema escuro limitado ao texto, com alinhamento vertical corrigido.
- Texto atualizado para Etapa UPX (Geral).

## 1.0.11

- Carregar perfil preserva a lista atual, as marcações e a disponibilidade de Iniciar. Extensões e subdiretórios do perfil são usados na próxima listagem solicitada pelo usuário. Uma lista já pendente antes do carregamento continua pendente.

## 1.0.10

- Corrigido o botão Marcar: tamanho de 86 × 29 e posição entre Parar após atual e Remover, sem sobreposição. Um argumento indevido na criação do controle deslocava suas coordenadas e dimensões.

## 1.0.9

- **Remover** retira os itens marcados da grid; não exclui arquivos do disco nem altera as origens. Os itens podem reaparecer ao listar as origens novamente.
- Restaurar padrões mantém a lista e o estado de disponibilidade de Iniciar. As opções padrão de extensões/subdiretórios se aplicam à próxima listagem.
- Coluna Compressão/Descompressão dimensionada pelo texto mais longo, no idioma atual.
- Output em Consolas; totalizadores alinhados com pontos e separador de 160 hífens.
- Descompressão: barra numérica preenchida pela proporção do tamanho observado no arquivo temporário em relação ao tamanho original consultado com UPX -l. A consulta e a observação são somente leitura. O UPX continua responsável por todas as alterações nos arquivos.
- Enquanto o UPX trabalha em memória e ainda não grava dados, o percentual pode ficar parado. Arquivos pequenos podem ir diretamente de 0% para 100%. Caso o tamanho original ou o temporário não esteja acessível, permanece em 0% até concluir; não inventa percentuais por tempo. A medida é da saída gravada, não do trabalho interno do descompressor.
- Progresso limitado a 99% antes de o processo encerrar; ao encerrar a tentativa, 100% com sucesso/falha no status. O total pondera cada fração pelo tamanho do arquivo de entrada; com um único arquivo, as barras coincidem.
