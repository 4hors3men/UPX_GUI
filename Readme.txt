UPX GUI 1.0.41
Graphical interface for UPX — Windows 10/11 x64
Caio Fonseca | Copyright © 2026. All rights reserved.

WHAT IS UPX GUI?
UPX GUI is a graphical interface for UPX — the Ultimate Packer for
eXecutables —, a free, open-source executable packer. UPX compresses
executable files (programs, libraries and other supported formats) so they
take up less disk space, while remaining fully runnable: a compressed file
unpacks itself in memory when executed, with no change in behavior.
UPX GUI brings UPX to a native Windows window: add files or folders,
choose the action (Compress, Decompress, Test integrity or Query), tune
the compression level, algorithm and advanced options, and follow progress
and results in a grid — without typing commands. It runs on Windows 10/11
x64 and bundles the official UPX 5.2.1.

HOW TO RUN
Open UPX_GUI.exe. The package includes upx.exe. Use Locate to select
another UPX engine.

KEYBOARD SHORTCUTS
Alt+C  Clear list (sources and grid; does not delete files from disk).
Alt+L  List files from the sources, according to extensions and subdirectories.
Alt+S  Start the chosen action for the marked files.
Alt+P  Open the Stop execution menu (I: Immediately; A: After current file).
Alt+P, I  Immediately interrupt the running UPX and cancel the rest of the batch.
Alt+E  Export results (CSV) or log (TXT).
Alt+I  Import a CSV list.
Alt+R  Remove the marked items from the grid (does not delete files from disk).
Alt+M  Open the Mark menu.
Alt+B  Open the Backups… menu (requires marked items).
Alt+X  Open the Context menu (A: Add; R: Remove).
Alt+G  Clear log.
Alt+O  Open Advanced options.
Ctrl+T Toggle Dark theme.
Alt+F  Open Profiles….
Alt+A  Add files.
Alt+D  Add directory.
F1     Open About.
Ctrl+A Select all text, when focus is on the log.
Ctrl+B Toggle Create backup before changing.
Ctrl+C Select Compress.
Ctrl+D Select Decompress.
Ctrl+Shift+T Select Test integrity.
Ctrl+L Select Query (UPX -l).

The Ctrl+C, Ctrl+D, Ctrl+Shift+T and Ctrl+L shortcuts only select the action;
Alt+S starts processing. With focus on the log, Ctrl+C copies the selected
text. Outside it, it selects Compress. Dialogs keep their native shortcuts.
Control hints show the command and the combination in parentheses.
The Action combo shows the four shortcuts in its hint. Hints follow the language.

Shortcuts are the same in the nine languages, respect disabled buttons
and do not trigger main-window commands during dialogs or listing.
Holding a key does not repeat its command.
Tab / Shift+Tab: move between controls.
Ctrl+click: select several grid rows.
Shift+click: select a range of rows.
Space on the grid: toggle the mark, following the native Windows behavior.
ESC does not close the main window. It closes internal windows that allow
closing; the loading window waits for the search to finish.

MARK MENU SHORTCUTS
Open with Alt+M and press the corresponding letter (e.g. Alt+M, T).
Letters are unique and fixed in the nine languages, shown in the menu itself:
L - Selected rows
D - Selected rows (Unmark)
T - All
E - With error
I - Invert marking
N - None
C - Compressed
S - Decompressed
O - Test OK
U - Queried
F - In queue
A - Not started
The initial is prioritized; on collisions, another letter from the text is used.
When the letter does not exist in the translation, it appears in parentheses.
ESC closes the menu without changing the marks.

USAGE FLOW
1. Add files and/or directories, via the buttons or drag and drop.
2. Enable Subdirectories to include inner folders.
3. Click List files. An animation appears and blocks interaction
   until the search finishes. Found files appear in the grid.
4. Choose Compress, Decompress, Test integrity or Query (UPX -l).
5. Adjust level/strategy, algorithm, filter and Advanced options when applicable.
6. Mark the desired files and click Start.
7. Check the result, sizes and log. When finished, a dialog appears.

SELECTION, MARKING AND REMOVAL
Selecting a row (highlight) is different from marking its checkbox.
In dark mode, only selected rows are blue; marking does not select.
In the Mark menu:
- Selected rows: marks the highlighted rows and keeps the other marks.
- Selected rows (Unmark): unmarks only the highlighted rows.
- All: marks all items.
- With error: marks only items with a failure in the last recorded result.
- Invert marking: swaps marked for unmarked and vice versa.
- None: unmarks all.
- Compressed, Decompressed, Test OK, Queried, In queue and Not started:
  mark only items with the corresponding status.
Remove takes the marked items out of the grid; it does not delete the files
from disk. A new listing may bring the removed items back.
Click a column header to sort its values.
The sources area allows adjusting the height with the splitter below it.

IMPORT CSV REPORT
Use Import… beside Export… to load an already filtered list.
It accepts UPX GUI CSV reports with headers in the nine languages, UTF-8,
semicolon separator, quoted fields and paths in the last column.
You may remove rows from the report before importing it; keep the header.
The grid is replaced by the valid files from the CSV, all initially marked.
There is no directory expansion or extension filter application at this stage.
Missing files, duplicates, directories, links and the application/engine in use
are ignored and counted. An invalid CSV or one without valid files keeps the list.
Recognized statuses are preserved for marking by result; sizes and
formats are read again from disk. Relative paths use the CSV folder.
Importing does not start processing: choose the action and click Start.
A new List files action uses the configured sources again.
Export saves all current grid rows, in the displayed order; to export
only a subset, remove from the grid the rows you do not want to include.

PROGRESS
The upper bar represents the current file; the lower bar represents the batch.
On compression, progress comes from the indicators issued by UPX.
On decompression, since 1.0.14, the percentage is a time ESTIMATE:
- Base: input file size and duration of the successes of the same batch.
- First file: initial hypothesis of 16 MiB/s plus 0.2 s of startup.
- Other files: speed computed as total bytes / accumulated time
  of the successes, discounting the initial 0.2 s per file.
- The model restarts each batch. Failures do not enter the calibration.
- Percentage = elapsed time / estimated duration, limited to 99% while
  the process is running; it does not go backwards and reaches 100% when
  the attempt ends. The status reports success or failure.
- CPU, disk, algorithm and format may make the estimate inaccurate.
  It may remain at 99% until completion. Fast files may jump
  directly to 100%. It does not represent an internal UPX measurement.
The total remains weighted by the input file sizes, including
the fraction of the current file. With a single marked file for processing,
only the overall bar is shown. With several files, both bars appear.
Only the Decompress action uses this time estimate.

RESULTS AND OUTPUT
Before / After: sizes in bytes.
Difference (bytes): After - Before. Negative on compression; positive on decompression.
Ratio (%): After / Before x 100.
Difference (%): (After - Before) / Before x 100.
The sign depends on the sizes of each result, not on the selected action.
Equal values produce zero; without a final size or Before zero, the percentage
is undefined (—). The same convention is used in the grid, sorting and CSV.
The Bytes reduced totalizer keeps the savings calculation: Before - After.
The grid also reports format, extension and full path.
At the end of the log there is a separator of 148 hyphens and these aligned totalizers:
- Processed files (total): finished attempts.
- Processed files (success): successful attempts.
- Processed files (failure): attempts with an error.
- Success ratio (%): successful files / attempts x 100.
- Processed bytes (total): input sizes of the whole marked batch.
- Processed bytes (success): input sizes of the successes.
- Processed bytes (failure): input sizes of the items without success.
- Resulting bytes: sum of the available final sizes; when there is
  no final size, it uses the input size (includes items not started).
- Bytes reduced: sum of Before - After of the successes.
- Processed bytes - success (%): success bytes / total bytes x 100.
- Processed bytes - failure (%): bytes without success / total bytes x 100.
- Resulting bytes (%): resulting bytes / total bytes x 100 (total ratio).
- Bytes reduced (%): reduced bytes / total bytes x 100.
Items not started after a stop do not count as failed files, but
 their bytes remain in the without-success share, preserving the batch totals.
Divisions by zero result in 0.00%. Reduction may be negative on decompression.
The output uses Consolas. Export allows saving CSV or TXT.
The trash-icon button, to the right of the file status, clears the log.
The Clear log hint appears on hover. During a batch, new messages
 keep being added after clearing; the grid is not erased.

SETTINGS, PROFILES AND APPEARANCE
Profiles… > Save profile / Load profile use JSON for basic and advanced options,
action, extensions, subdirectories, backup, language and theme.
Load profile and Restore defaults preserve the ready list and the marks.
New extensions and subdirectories are applied on the next requested listing.
Keep settings stores preferences on close, in:
%LOCALAPPDATA%\CaioFonseca\UPX_GUI
Restore defaults includes advanced options; it preserves theme, language and UPX engine.
Dark theme toggles the theme. The globe button to the right of About opens the
 language menu with flags and indicates the current language. Available:
 Portuguese-BR, English, Spanish, Italian, German, French, Russian,
 Simplified Chinese and Hindi.
The provided globe was embedded in the executable and needs no external image.
The language is saved in the preferences and in the JSON profiles. The raw text
issued by UPX and technical library errors remain in the source language.

UPX FILES AND OPTIONS
Compression/decompression operations change the original files.
Create backup before changing generates file.ext.UPX.bak. If it already exists, it uses
file.ext.1.UPX.bak, file.ext.2.UPX.bak etc., without overwriting previous
backups. Old .bak and .N.bak backups remain recognized.
Support for each format/option depends on the selected UPX engine.
The --exact option is not supported by UPX 5.2.1 for Windows PE executables;
the interface validates this combination. See UPX Help for engine options.
The application and the engine itself in use are excluded from processing.
The required permissions depend on the folder of the files. Elevated
drag is supported when allowed by Windows; the selection buttons can
also be used. No prompt is shown during processing.

SOURCE CODE AND LICENSES
Sources: src. Build with Visual Studio 2022: Compilar_VS2022.cmd.
Detailed instructions/history: LEIA-ME.md. Validations: VALIDACAO.md.
UPX is an independent project by Markus Oberhumer, Laszlo Molnar and John Reiser.
UPX licenses in UPX-licencas; picojson license also included.

BACKUPS
The Backups… button is enabled only with marked items in the grid and outside
 a processing. Rows only highlighted do not count as marking.
Restore backups uses file.ext.bak or, when there are several backups,
 the copy with the highest number (file.ext.1.bak, .2.bak, etc.).
After confirmation, it prepares a complete copy, deletes the current file and puts
 the copy in the original name. The .bak backup is kept. A missing current file
 can also be restored from a row already present in the grid.
If the final replacement fails, the backup and the temporary copy are kept;
 the log reports the error and the path involved.
Delete backups (ALL) removes all .bak and .N.bak copies of the marked items,
 after confirmation. It does not remove files of other items.
The log reports a missing backup and per-file errors. When finished, it shows successes
 and failures per marked item; deletion also shows how many backups it deleted.
Stop after current interrupts before the next item. No action expands folders.

BUILD
The script writes the full diagnostics to build\compilacao.log and preserves
 the previous executable if the build fails.

VERSION HISTORY

CHANGES 1.0.41
Perfis… button menu drawn according to the theme (before it stayed light
 in dark theme). The Stop execution menu had the same problem and was
 converted together.

CHANGES 1.0.40
Grid scrollbar dark in dark theme (the ListView keeps the
 DarkMode_Explorer theme). The button is now called "Menu contexto"
 (before "Menu de contexto").

CHANGES 1.0.39
Options band layout per the new mockup: Level / strategy (188), Algorithm
 (169) and Filter (190) combos wider and to the right; Advanced options…
 (188), Perform backup at x=221, Backups… (190), Context menu (137) at
 x=611; Perfis… and UPX Help anchored to the right.

CHANGES 1.0.38
Options band layout per the mockup: Level / strategy, Algorithm and Filter
 combos narrower and to the left; button row with Advanced options…,
 Perform backup, Backups…, Context menu, Perfis… and UPX Help. The backup
 checkbox is now called "Perform backup". Combo dropdowns open 310 wide.
 Advanced options title bar dark in dark theme; combo arrow buttons dark
 in dark theme.

CHANGES 1.0.37
Context menu becomes a split button: Add registers the UPX GUI menu in
 Explorer; Remove deletes the registration. The unavailable option stays
 gray. Alt+X opens the menu (A: Add; R: Remove). The Marcar, Backups…
 and Context menu menus follow the light/dark theme. Dark theme moves
 beside Add directory…. Fixed the selection bar color of the combos in
 Advanced options in dark theme.

CHANGES 1.0.33
Immediately uses only Alt+P, I: open Stop execution with Alt+P, release
 the keys and press I. Alt+X removed. Menu and hints updated.

CHANGES 1.0.32
Stop execution groups Immediately and After current file. Opens with Alt+P;
 release the keys and use I or A. Alt+X remains the direct access to immediate
 stop. After requesting a stop at the end of the file, you can reopen the menu
 and bring it forward to Immediately. Confirmation and recovery from the
 temporary copy remain the same as in the previous version.
The Marcar, Perfis…, Stop execution and Backups… buttons show an arrow on
 the right. Both the text and the arrow open the menu. Arrows adapted to
 both themes. With only one marked file (or only one file in the list), only
 the overall bar appears; during processing, this mode stays fixed.
With several marked files, the individual and overall bars appear.
Hovering over a row only shows the hint when needed; selection is still done
 by click or keyboard. Hover does not change selection or marking. Name, path
 and details hints are kept.

CHANGES 1.0.31
New Interrupt now button (Alt+X), beside the batch status.
After confirmation, it ends the running UPX process, waits for its exit and
 cancels the remaining files. Stop after current (Alt+P) remains available.
For compression/decompression, a temporary copy of the original is prepared
 before starting UPX, even with Create backup unchecked. This adds
 a file copy and requires free space in the source directory.
If there is an interruption, the application tries to restore the original
 from that copy. If restoration fails (e.g. locked by another program), the
 original copy remains available and its full path is reported in the
 log/details. Interruption during preparation is applied before starting UPX,
 after finishing the copy in progress.
On success, the copy only becomes a permanent .UPX.bak backup if Create backup
 is checked; otherwise it is discarded. Previous backups are kept.
Auxiliary files left by UPX itself after a forced termination are not
 removed automatically, to avoid deleting pre-existing files.
The interrupted file appears with Interrupted status (or Error if
 recovery fails), cancellation code 995, and does not count as success.
The bar keeps the last known fraction, without artificially completing
 to 100%; remaining items stay Not started. Test and Query can also be
 interrupted; these actions do not need the recovery copy.

CHANGES 1.0.30
Fixed the initial jump to 50% when the first UPX step issued is 2/2
 and starts with the bar empty: previous steps without issued progress
 are no longer credited as completed work. Consecutive steps
 continue contributing normally to the file progress.
Partial terminal updates do not combine a new step with the filled
 bar of the previous step. Reading also considers names with accents.
On decompression, the estimate starts at the first sample after the
 creation of the process, without including the window/terminal
 preparation time. The total remains weighted by input sizes; for a single
 file, total progress equals file progress. The 100% indication
 remains reserved for the end of processing.

CHANGES 1.0.29
With focus on the log, Ctrl+A selects all text. Ctrl+C copies the selection.
The selection remains preserved as new messages arrive.

CHANGES 1.0.28
The delete-ALL confirmation shows selected files, files actually
 with backups and total backups found.
New backups: file.ext.UPX.bak, file.ext.1.UPX.bak etc.
Restore, delete and count also recognize the old .bak/.N.bak backups.
When choosing the most recent, the .UPX.bak family has priority over the
 old one; within each family, the highest numeric version is used.
Profiles: Alt+F, release the keys and press S to Save or C to Load.
Dark theme: Ctrl+T. Test integrity moved to Ctrl+Shift+T to avoid a
 conflict. The old Alt+T no longer toggles the theme. Hints updated.

CHANGES 1.0.27
The Delete backups (ALL) confirmation shows the total existing backups
 of the marked files, in addition to the file count. Example: 3 + 2 = 5.
Deletion uses the count made before confirming; backups that appear
 after the count do not enter this operation. Read failures are reported.
New shortcuts: Alt+O, Alt+T, Alt+F, Alt+A, Alt+D and F1 (described above).
Details (output) column: the term output stays the same in the nine languages.
About window with the application icon. Profiles and previous data are preserved.
Size-optimized build with link-time optimization (LTO/IPO).
The delivered 1.0.27 executable is 898,560 bytes, versus 1,062,400 bytes
 for version 1.0.26 (15.42% reduction). For the same 1.0.27 code,
 the standard -Os build produced 1,068,544 bytes; -Oz with LTO produced
 898,560 bytes (15.91% reduction). Values without additional UPX packing.
In Visual Studio, the script uses /O1 /GL and /LTCG, keeping the static runtime.
The size generated by MSVC may differ from the delivered executable (Clang/Zig).

CHANGES 1.0.26
Details (output) omits the upx: label and the file path before the message.
The full log continues preserving the original UPX output.
Select the text in the log with the mouse and press Ctrl+C to copy.
With focus on the log, Ctrl+C has priority over the Compress shortcut.
The arrival of new messages preserves the selection; while dragging the
 mouse, the visual update stays pending until the button is released.

CHANGES 1.0.25
Alt+B opens Backups. With the menu open: R restores, A deletes only the
 most recent backup per marked item and T deletes ALL backups of those items.
Use Alt+B, release the keys and press R/A/T. Ctrl+B still toggles
 Create backup before changing. Letters are the same in the nine languages.
Most recent follows the version sequence: highest numeric .N.bak suffix;
 without numbered versions, it uses .bak. Other files are not deleted.
The Details (output) column shows exit code, result and UPX error messages.
The CSV report includes this detail and remains importable.
Name, full path and details show the full text when hovering over a
 truncated cell. The Details column is after Full path.

CHANGES 1.0.24
Backup conditioned on success: prepares a temporary copy of the original
 before running UPX. Only exit code zero publishes the .bak file.
Execution failure discards only this attempt's temporary copy, without
 deleting previous backups. Test/Query do not create backups.
Problems discarding or publishing are reported in the log, with the path.

CHANGES 1.0.22
Single-line status, with ellipsis when needed; full summaries in the log
 and dialog. Side buttons follow the list height. English success label:
 Processed bytes (success), with the same description pattern in the
 other languages.

================================================================================
PORTUGUÊS
================================================================================

UPX GUI 1.0.41
Interface gráfica para UPX — Windows 10/11 x64
Caio Fonseca | Copyright © 2026. Todos os direitos reservados.

O QUE É O UPX GUI?
UPX GUI é uma interface gráfica para o UPX — o Ultimate Packer for
eXecutables —, um compactador de executáveis gratuito e de código aberto.
O UPX comprime arquivos executáveis (programas, bibliotecas e outros
formatos suportados) para que ocupem menos espaço em disco, continuando
totalmente executáveis: o arquivo comprimido se descompacta sozinho na
memória ao ser executado, sem mudança de comportamento. O UPX GUI traz
o UPX para uma janela nativa do Windows: adicione arquivos ou pastas,
escolha a ação (Comprimir, Descomprimir, Testar integridade ou Consultar),
ajuste nível de compressão, algoritmo e opções avançadas, e acompanhe o
progresso e os resultados numa grade — sem digitar comandos. Roda em
Windows 10/11 x64 e acompanha o UPX oficial 5.2.1.

COMO EXECUTAR
Abra UPX_GUI.exe. O pacote inclui upx.exe. Use Localizar para selecionar
outro motor UPX.

ATALHOS DO TECLADO
Alt+C  Limpar lista (origens e grid; não exclui arquivos do disco).
Alt+L  Listar arquivos das origens, conforme extensões e subdiretórios.
Alt+S  Iniciar a ação escolhida para os arquivos marcados.
Alt+P  Abrir menu Parar execução (I: Imediatamente; A: Após arquivo atual).
Alt+P, I  Interromper imediatamente o UPX atual e cancelar o restante do lote.
Alt+E  Exportar resultados (CSV) ou log (TXT).
Alt+I  Importar lista CSV.
Alt+R  Remover da grid os itens marcados (não exclui arquivos do disco).
Alt+M  Abrir menu Marcar.
Alt+B  Abrir menu Backups… (requer itens marcados).
Alt+X  Abrir menu Menu contexto (A: Adicionar; R: Remover).
Alt+G  Limpar log.
Alt+O  Abrir Opções avançadas.
Ctrl+T Alternar Tema escuro.
Alt+F  Abrir Perfis….
Alt+A  Adicionar arquivos.
Alt+D  Adicionar diretório.
F1     Abrir Sobre.
Ctrl+A Selecionar todo o texto, quando o foco estiver no log.
Ctrl+B Alternar Criar backup antes de alterar.
Ctrl+C Selecionar Comprimir.
Ctrl+D Selecionar Descomprimir.
Ctrl+Shift+T Selecionar Testar integridade.
Ctrl+L Selecionar Consultar (UPX -l).

Os atalhos Ctrl+C, Ctrl+D, Ctrl+Shift+T e Ctrl+L apenas selecionam a ação; Alt+S inicia o processamento.
Com o foco no log, Ctrl+C copia o texto selecionado. Fora dele, seleciona
Comprimir. Diálogos mantêm seus atalhos nativos.
As dicas dos controles exibem o comando e a combinação entre parênteses.
O combo Ação mostra os quatro atalhos em sua dica. As dicas acompanham o idioma.

Os atalhos são iguais nos nove idiomas, respeitam botões desabilitados
e não acionam comandos da janela principal durante diálogos ou a listagem.
Manter uma tecla pressionada não repete seu comando.
Tab / Shift+Tab: navegar pelos controles.
Ctrl+clique: selecionar várias linhas da grid.
Shift+clique: selecionar um intervalo de linhas.
Espaço na grid: alternar a marcação conforme o comportamento nativo do Windows.
ESC não fecha a janela principal. Fecha as janelas internas que permitem
fechamento; a janela de carregamento aguarda o término da busca.

ATALHOS DO MENU MARCAR
Abra com Alt+M e pressione a letra correspondente (ex.: Alt+M, T).
As letras são únicas e fixas nos nove idiomas, indicadas no próprio menu:
L - Linhas selecionadas
D - Linhas selecionadas (Desmarcar)
T - Todos
E - Com erro
I - Inverter marcação
N - Nenhum
C - Comprimido
S - Descomprimido
O - Teste OK
U - Consultado
F - Na fila
A - Não iniciado
Prioriza-se a inicial; nas colisões, usa-se outra letra do texto.
Quando a letra não existe na tradução, ela aparece entre parênteses.
ESC fecha o menu sem alterar as marcações.

FLUXO DE USO
1. Adicione arquivos e/ou diretórios, pelos botões ou arrastando e soltando.
2. Ative Subdiretórios para incluir pastas internas.
3. Clique em Listar arquivos. Uma animação aparece e bloqueia a interação
   até a busca terminar. Arquivos encontrados aparecem na grid.
4. Escolha Comprimir, Descomprimir, Testar integridade ou Consultar (UPX -l).
5. Ajuste nível/estratégia, algoritmo, filtro e Opções avançadas quando aplicável.
6. Marque os arquivos desejados e clique em Iniciar.
7. Consulte o resultado, os tamanhos e o log. Ao terminar, aparece um diálogo.

SELEÇÃO, MARCAÇÃO E REMOÇÃO
Selecionar uma linha (realce) é diferente de marcar seu checkbox.
No modo escuro, só as linhas selecionadas ficam azuis; marcar não seleciona.
No menu Marcar:
- Linhas selecionadas: marca as linhas realçadas e mantém as demais marcações.
- Linhas selecionadas (Desmarcar): desmarca somente as linhas realçadas.
- Todos: marca todos os itens.
- Com erro: marca somente itens com falha no último resultado registrado.
- Inverter marcação: troca marcados por desmarcados e vice-versa.
- Nenhum: desmarca todos.
- Comprimido, Descomprimido, Teste OK, Consultado, Na fila e Não iniciado:
  marcam somente os itens com o status correspondente.
Remover retira da grid os itens marcados; não exclui os arquivos do disco.
Uma nova listagem pode trazer novamente os itens removidos.
Clique no cabeçalho de uma coluna para ordenar seus valores.
A área de origens permite ajustar a altura pelo divisor abaixo dela.

IMPORTAR RELATÓRIO CSV
Use Importar… ao lado de Exportar… para carregar uma lista já filtrada.
Aceita relatórios CSV do UPX GUI com cabeçalhos nos nove idiomas, UTF-8,
separador ponto e vírgula, campos entre aspas e caminhos na última coluna.
Você pode retirar linhas do relatório antes de importá-lo; mantenha o cabeçalho.
A grid é substituída pelos arquivos válidos do CSV, todos inicialmente marcados.
Não há expansão de diretórios nem aplicação do filtro de extensões nessa etapa.
Arquivos ausentes, repetidos, diretórios, links e a aplicação/motor em uso são
ignorados e contabilizados. CSV inválido ou sem arquivos válidos mantém a lista.
Status reconhecidos são preservados para a marcação por resultado; tamanhos e
formatos são lidos novamente do disco. Caminhos relativos usam a pasta do CSV.
A importação não inicia processamento: escolha a ação e clique em Iniciar.
Uma nova ação Listar arquivos usa novamente as origens configuradas.
Exportar salva todas as linhas atuais da grid, na ordem exibida; para exportar
apenas um subconjunto, remova da grid as linhas que não quer incluir.

PROGRESSO
A barra superior representa o arquivo atual; a inferior representa o lote.
Na compressão, o progresso vem dos indicadores emitidos pelo UPX.
Na descompressão, desde 1.0.14, o percentual é uma ESTIMATIVA temporal:
- Base: tamanho do arquivo de entrada e duração dos sucessos do mesmo lote.
- Primeiro arquivo: hipótese inicial de 16 MiB/s mais 0,2 s de inicialização.
- Demais arquivos: velocidade calculada por bytes totais / tempo acumulado
  dos sucessos, descontando a parcela inicial de 0,2 s por arquivo.
- O modelo reinicia a cada lote. Falhas não entram na calibração.
- Percentual = tempo decorrido / duração estimada, limitado a 99% enquanto
  o processo estiver em execução; não retrocede e chega a 100% ao encerrar
  a tentativa. O status informa se houve sucesso ou falha.
- CPU, disco, algoritmo e formato podem tornar a estimativa imprecisa.
  Ela pode permanecer em 99% até concluir. Arquivos rápidos podem saltar
  diretamente para 100%. Não representa uma medição interna do UPX.
O total continua ponderado pelos tamanhos dos arquivos de entrada, incluindo
a fração do arquivo atual. Com um único arquivo marcado para processamento,
apenas a barra geral é exibida. Com vários arquivos, aparecem as duas barras.
Apenas a ação Descomprimir usa essa estimativa por tempo.

RESULTADOS E OUTPUT
Antes / Depois: tamanhos em bytes.
Diferença (bytes): Depois - Antes. Negativa na compressão; positiva na descompressão.
Ratio (%): Depois / Antes x 100.
Diferença (%): (Depois - Antes) / Antes x 100.
O sinal depende dos tamanhos de cada resultado, não da ação selecionada.
Valores iguais geram zero; sem tamanho final ou Antes zero, percentual indefinido (—).
A mesma convenção é usada na grid, ordenação e CSV.
O totalizador Bytes reduzidos mantém o cálculo de economia: Antes - Depois.
A grid também informa formato, extensão e caminho completo.
Ao fim do log há um separador de 148 hífens e estes totalizadores alinhados:
- Arquivos processados (total): tentativas concluídas.
- Arquivos processados (sucesso): tentativas com sucesso.
- Arquivos processados (falha): tentativas com erro.
- Razão de sucesso (%): arquivos com sucesso / tentativas x 100.
- Bytes processados (total): tamanhos de entrada de todo o lote marcado.
- Bytes processados (sucesso): tamanhos de entrada dos sucessos.
- Bytes processados (falha): tamanhos de entrada dos itens sem sucesso.
- Bytes resultantes: soma dos tamanhos finais disponíveis; quando não houver
  tamanho final, usa o tamanho de entrada (inclui itens não iniciados).
- Bytes reduzidos: soma de Antes - Depois dos sucessos.
- Bytes processados - sucesso (%): bytes sucesso / bytes total x 100.
- Bytes processados - falha (%): bytes sem sucesso / bytes total x 100.
- Bytes resultantes (%): bytes resultantes / bytes total x 100 (ratio total).
- Bytes reduzidos (%): bytes reduzidos / bytes total x 100.
Itens não iniciados após uma parada não contam como arquivos com falha, mas
 seus bytes permanecem na parcela sem sucesso, preservando os totais do lote.
Divisões por zero resultam em 0,00%. Redução pode ser negativa na descompressão.
O output usa Consolas. Exportar permite salvar CSV ou TXT.
O botão com ícone de lixeira, à direita do status do arquivo, limpa o log.
A dica Limpar log aparece ao passar o mouse. Durante um lote, novas mensagens
 continuam sendo adicionadas após a limpeza; a grid não é apagada.

CONFIGURAÇÕES, PERFIS E APARÊNCIA
Perfis… > Salvar perfil / Carregar perfil usam JSON para opções básicas, avançadas,
ação, extensões, subdiretórios, backup, idioma e tema.
Carregar perfil e Restaurar padrões preservam a lista pronta e as marcações.
Novas extensões e subdiretórios são aplicados na próxima listagem solicitada.
Manter configurações guarda preferências ao fechar, em:
%LOCALAPPDATA%\CaioFonseca\UPX_GUI
Restaurar padrões inclui opções avançadas; preserva tema, idioma e motor UPX.
Tema escuro alterna o tema. O botão de globo à direita de Sobre abre o menu
 de idiomas com bandeiras e indica o idioma atual. Disponíveis: Português-BR,
Inglês, Espanhol, Italiano, Alemão, Francês, Russo, Chinês simplificado e Hindi.
O globo enviado foi incorporado ao executável e não exige imagem externa.
O idioma é salvo nas preferências e nos perfis JSON. O texto bruto emitido
pelo UPX e erros técnicos de bibliotecas permanecem no idioma de origem.

ARQUIVOS E OPÇÕES UPX
As operações de compressão/descompressão alteram os arquivos originais.
Criar backup antes de alterar gera arquivo.ext.UPX.bak. Se já existir, usa
arquivo.ext.1.UPX.bak, arquivo.ext.2.UPX.bak etc., sem sobrescrever backups
anteriores. Backups antigos .bak e .N.bak continuam reconhecidos.
O suporte de cada formato/opção depende do motor UPX selecionado.
A opção --exact não é suportada pelo UPX 5.2.1 para executáveis Windows PE;
a interface valida essa combinação. Consulte Ajuda UPX para opções do motor.
A aplicação e o próprio motor em uso são excluídos do processamento.
As permissões necessárias dependem da pasta dos arquivos. Há suporte ao
arraste elevado quando permitido pelo Windows; os botões de seleção também
podem ser usados. Nenhum prompt é exibido durante o processamento.

CÓDIGO-FONTE E LICENÇAS
Fontes: src. Compilação com Visual Studio 2022: Compilar_VS2022.cmd.
Instruções detalhadas/histórico: LEIA-ME.md. Validações: VALIDACAO.md.
UPX é um projeto independente de Markus Oberhumer, Laszlo Molnar e John Reiser.
Licenças do UPX em UPX-licencas; licença picojson também incluída.

BACKUPS
O botão Backups… fica habilitado somente com itens marcados na grid e fora
 de um processamento. Linhas apenas realçadas não contam como marcação.
Restaurar backups usa arquivo.ext.bak ou, quando houver vários backups,
 a cópia com maior número (arquivo.ext.1.bak, .2.bak, etc.).
Após confirmação, prepara uma cópia completa, exclui o arquivo atual e coloca
 a cópia no nome original. O backup .bak é mantido. Arquivo atual ausente
 também pode ser restaurado a partir de uma linha já presente na grid.
Caso a substituição final falhe, o backup e a cópia temporária são mantidos;
 o log informa o erro e o caminho envolvido.
Apagar backups (TODOS) remove todas as cópias .bak e .N.bak dos itens marcados,
 após confirmação. Não remove arquivos de outros itens.
O log reporta backup ausente e erros por arquivo. Ao concluir, exibe sucessos
 e falhas por item marcado; a exclusão também mostra quantos backups apagou.
Parar após atual interrompe antes do próximo item. Nenhuma ação expande pastas.

COMPILAÇÃO
O script grava o diagnóstico completo em build\compilacao.log e preserva
 o executável anterior caso a compilação falhe.

HISTÓRICO DE VERSÕES

ALTERAÇÕES 1.0.41
Menu do botão Perfis… desenhado conforme o tema (antes ficava claro no tema escuro). O menu Parar execução tinha o mesmo problema e foi convertido junto.

ALTERAÇÕES 1.0.40
Barra de rolagem da grid dos arquivos escura no tema escuro (a ListView mantém o tema DarkMode_Explorer). O botão passa a se chamar "Menu contexto" (antes "Menu de contexto").

ALTERAÇÕES 1.0.39
Layout da faixa de opções conforme o novo mockup: combos Nível / estratégia (188), Algoritmo (169) e Filtro (190) mais largos e à direita; botões Opções avançadas… (188), Realizar backup em x=221, Backups… (190), Menu de contexto (137) em x=611; Perfis… e Ajuda UPX ancorados à direita.

ALTERAÇÕES 1.0.38
Layout da faixa de opções conforme o mockup: combos Nível / estratégia, Algoritmo e Filtro mais estreitos e à esquerda; linha de botões com Opções avançadas…, Realizar backup, Backups…, Menu de contexto, Perfis… e Ajuda UPX. O checkbox de backup passa a se chamar "Realizar backup". Dropdowns dos combos abrem com 310 de largura. Barra de título de Opções avançadas escura no tema escuro; botões de seta dos combos escuros no tema escuro.

ALTERAÇÕES 1.0.37
Menu de contexto vira botão com seta: Adicionar registra o menu UPX GUI no
 Explorer; Remover apaga o registro. A opção indisponível fica cinza. Alt+X
 abre o menu (A: Adicionar; R: Remover). Os menus Marcar, Backups… e Menu
 de contexto seguem o tema claro/escuro. Tema escuro passa para o lado de
 Adicionar diretório…. Corrigida a cor da barra de seleção dos combos em
 Opções avançadas no tema escuro.

ALTERAÇÕES 1.0.33
Imediatamente usa apenas Alt+P, I: abra Parar execução com Alt+P, solte
 as teclas e pressione I. Alt+X removido. Menu e hints atualizados.

ALTERAÇÕES 1.0.32
Parar execução reúne Imediatamente e Após arquivo atual. Abre por Alt+P;
 solte as teclas e use I ou A. Alt+X continua sendo o acesso direto à parada
 imediata. Após solicitar parada ao terminar o arquivo, é possível reabrir
 o menu e antecipar para Imediatamente. A confirmação e a recuperação da
 cópia temporária permanecem iguais às da versão anterior.
Os botões Marcar, Perfis…, Parar execução e Backups… exibem seta à direita.
Tanto o texto quanto a seta abrem o menu. Setas adaptadas aos dois temas.
Com somente um arquivo marcado (ou somente um arquivo na lista), aparece
 apenas a barra geral; durante o processamento, esse modo permanece fixo.
Com vários arquivos marcados, aparecem as barras individual e geral.
Posicionar o mouse sobre uma linha apenas exibe o hint quando necessário;
 seleção continua sendo feita por clique ou teclado. O hover não altera
 seleção nem marcação. Os hints de nome, caminho e detalhes são mantidos.

ALTERAÇÕES 1.0.31
Novo botão Interromper agora (Alt+X), ao lado do status do lote.
Após confirmação, encerra o processo UPX em execução, aguarda sua saída e
 cancela os arquivos restantes. Parar após atual (Alt+P) continua disponível.
Para compressão/descompressão, uma cópia temporária do original é preparada
 antes de iniciar o UPX, mesmo com Criar backup desmarcado. Isso acrescenta
 uma cópia de arquivo e requer espaço livre no diretório de origem.
Se houver interrupção, a aplicação tenta restaurar o original dessa cópia.
Se a restauração falhar (ex.: bloqueio por outro programa), a cópia original
 permanece disponível e seu caminho completo é informado no log/detalhes.
A interrupção durante a preparação será aplicada antes de iniciar o UPX,
 após terminar a operação de cópia em andamento.
Em sucesso, a cópia só vira backup permanente .UPX.bak se Criar backup estiver
 marcado; nos demais casos ela é descartada. Backups anteriores são mantidos.
Arquivos auxiliares deixados pelo próprio UPX após encerramento forçado não
 são removidos automaticamente, para evitar excluir arquivos preexistentes.
O arquivo interrompido aparece com status Interrompido (ou Erro se a
 recuperação falhar), código de cancelamento 995 e não conta como sucesso.
A barra mantém a última fração conhecida, sem completar artificialmente
 para 100%; itens restantes ficam Não iniciado. Testar e Consultar também
 podem ser interrompidos; essas ações não precisam da cópia de recuperação.

ALTERAÇÕES 1.0.30
Correção do salto inicial para 50% quando a primeira etapa emitida pelo UPX
 é 2/2 e começa com a barra vazia: etapas anteriores sem progresso emitido
 deixam de ser creditadas como trabalho concluído. Etapas consecutivas
 continuam contribuindo normalmente para o progresso do arquivo.
Atualizações parciais do terminal não combinam uma etapa nova com a barra
 preenchida da etapa anterior. A leitura também considera nomes com acentos.
Na descompressão, a estimativa começa na primeira amostra após a criação
 do processo, sem incluir o tempo de preparação da janela/terminal.
O total continua ponderado pelos tamanhos de entrada; para arquivo único,
 o progresso total é igual ao progresso do arquivo. A indicação de 100%
 continua reservada ao término do processamento.

ALTERAÇÕES 1.0.29
Com o foco no log, Ctrl+A seleciona todo o texto. Ctrl+C copia a seleção.
A seleção permanece preservada durante a chegada de novas mensagens.

ALTERAÇÕES 1.0.28
A confirmação de exclusão de TODOS exibe arquivos selecionados, arquivos
 efetivamente com backups e total de backups encontrados.
Novos backups: arquivo.ext.UPX.bak, arquivo.ext.1.UPX.bak etc.
Restaurar, apagar e contar também reconhecem os backups antigos .bak/.N.bak.
Ao escolher o mais recente, a família .UPX.bak tem prioridade sobre a antiga;
 dentro de cada família, usa a maior versão numérica.
Perfis: Alt+F, solte as teclas e pressione S para Salvar ou C para Carregar.
Tema escuro: Ctrl+T. Testar integridade passou para Ctrl+Shift+T para evitar
 conflito. O antigo Alt+T não alterna mais o tema. Hints atualizados.

ALTERAÇÕES 1.0.27
A confirmação Apagar backups (TODOS) mostra o total de backups existentes
 dos arquivos marcados, além da quantidade de arquivos. Exemplo: 3 + 2 = 5.
A exclusão usa a relação contada antes de confirmar; backups que surgirem
 depois da contagem não entram nessa operação. Falhas de leitura são reportadas.
Atalhos novos: Alt+O, Alt+T, Alt+F, Alt+A, Alt+D e F1 (descritos acima).
Coluna Detalhes (output): o termo output permanece igual nos nove idiomas.
Janela Sobre com ícone da aplicação. Perfis e dados anteriores são preservados.
Compilação otimizada para tamanho e otimização entre módulos (LTO/IPO).
O executável 1.0.27 entregue tem 898.560 bytes, contra 1.062.400 bytes
 da versão 1.0.26 (redução de 15,42%). Para o mesmo código 1.0.27,
 a compilação padrão -Os produziu 1.068.544 bytes; -Oz com LTO produziu
 898.560 bytes (redução de 15,91%). Valores sem empacotamento UPX adicional.
No Visual Studio, o script usa /O1 /GL e /LTCG, mantendo o runtime estático.
O tamanho gerado pelo MSVC pode diferir do executável entregue (Clang/Zig).

ALTERAÇÕES 1.0.26
Detalhe (output) omite o rótulo upx: e o caminho do arquivo antes da mensagem.
O log completo continua preservando a saída original do UPX.
Selecione o texto no log com o mouse e pressione Ctrl+C para copiar.
Com o foco no log, Ctrl+C tem prioridade sobre o atalho Comprimir.
A chegada de novas mensagens preserva a seleção; durante o arraste do mouse,
 a atualização visual fica pendente até soltar o botão.

ALTERAÇÕES 1.0.25
Alt+B abre Backups. Com o menu aberto: R restaura, A apaga somente o backup
 mais recente por item marcado e T apaga TODOS os backups desses itens.
Use Alt+B, solte as teclas e pressione R/A/T. Ctrl+B continua alternando
 a opção Criar backup antes de alterar. As letras são iguais nos nove idiomas.
Mais recente segue a sequência de versões: maior sufixo numérico .N.bak;
 sem versões numeradas, usa .bak. Outros arquivos não são apagados.
A coluna Detalhe (output) apresenta código de saída, resultado e mensagens
 de erro do UPX. O relatório CSV inclui esse detalhe e continua importável.
Nome, caminho completo e detalhe exibem o texto completo ao manter o mouse
 sobre uma célula truncada. A coluna Detalhe fica após Caminho completo.

ALTERAÇÕES 1.0.24
Backup condicionado ao sucesso: prepara uma cópia temporária do original antes
 de executar o UPX. Apenas código de saída zero publica o arquivo .bak.
Falha de execução descarta somente a cópia temporária desta tentativa, sem
 apagar backups anteriores. Testar/Consultar não criam backup.
Problemas ao descartar ou publicar são informados no log, com o caminho.

ALTERAÇÕES 1.0.22
Status em linha única, com reticências quando necessário; resumos completos
 no log e diálogo. Botões laterais acompanham a altura da lista. Rótulo
 inglês de sucesso: Processed bytes (success), com o mesmo padrão de
 descrição nos demais idiomas.
