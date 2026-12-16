#pragma once
#include <string>
#include <string_view>
#include <algorithm>
#include <map>
namespace i18n {
// UI changes occur on the main thread, only after the worker has joined.
inline bool english=false;
struct Entry { const wchar_t* pt; const wchar_t* en; };
inline constexpr Entry catalog[]={
    {L"Parar execução",L"Stop execution"},
    {L"Imediatamente",L"Immediately"},
    {L"Após arquivo atual",L"After current file"},
    {L"Interromper agora",L"Stop now"},
    {L"Interrompido",L"Interrupted"},
    {L"Interrompendo o processo atual…",L"Stopping the current process…"},
    {L"Interrupção: arquivo original restaurado.",L"Interrupted: original file restored."},
    {L"Cópia original preservada para recuperação: ",L"Original copy kept for recovery: "},
    {L"Interromper o UPX agora e cancelar o restante do lote? O arquivo atual será restaurado a partir da cópia temporária, se estiver sendo alterado.",L"Stop UPX now and cancel the rest of the batch? The current file will be restored from the temporary copy if it is being modified."},
    {L"Arquivos com backups: ",L"Files with backups: "},
    {L"Detalhes (output)",L"Details (output)"},
    {L"Backups existentes: ",L"Existing backups: "},
    {L"Falha ao contar backups: ",L"Could not count backups: "},
    {L"Apagar backups (mais recentes)",L"Delete backups (latest)"},
    {L"Apagar backups (TODOS)",L"Delete backups (ALL)"},
    {L"Apagar os backups mais recentes dos itens marcados?",L"Delete the latest backups of the marked items?"},
    {L"Detalhe (output)",L"Detail (output)"},
    {L"Linhas selecionadas (Desmarcar)",L"Selected rows (Unmark)"},
    {L"Importar…",L"Import…"},
    {L"Nenhum arquivo válido no CSV. A lista atual foi mantida.",L"No valid files in CSV. The current list was kept."},
    {L"CSV importado: ",L"CSV imported: "},
    {L" | Ignorados: ",L" | Skipped: "},
    {L"Falha ao importar CSV: ",L"Could not import CSV: "},
    {L"Idioma",L"Language"},
    {L"Caminho",L"Path"},
    {L"Status",L"Status"},
    {L"Selecionar arquivos",L"Select files"},
    {L"Selecionar pasta",L"Select folder"},
    {L"Exportar relatório",L"Export report"},
    {L"Executáveis",L"Executables"},
    {L"Executáveis e bibliotecas",L"Executables and libraries"},
    {L"Todos os arquivos",L"All files"},
    {L"Perfil UPX (JSON)",L"UPX profile (JSON)"},
    {L"Relatório CSV",L"CSV report"},
    {L"Log de processamento",L"Processing log"},

    {L"Linhas selecionadas",L"Selected rows"},
    {L" (estimado)",L" (estimated)"},
    {L"Tempo estimado de descompressão (s): ",L"Estimated decompression time (s): "},
    {L"Listando arquivos. Aguarde…",L"Listing files. Please wait…"},
    {L"Falha ao listar arquivos: ",L"Could not list files: "},
    {L"Remover",L"Remove"},
    {L"Adicionar",L"Add"},
    {L" (bytes)",L" (output bytes)"},
    {L"Marcar",L"Mark"},
    {L"Todos",L"All"},
    {L"Com erro",L"With errors"},
    {L"Inverter marcação",L"Invert selection"},
    {L"Nenhum",L"None"},
    {L"Descomprimindo…",L"Decompressing…"},

    {L"Redução (bytes)",L"Reduction (bytes)"},
    {L"Bytes não processados......: ",L"Unprocessed bytes...........: "},
    {L"Bytes processados (sucesso): ",L"Processed bytes (success): "},
    {L"Bytes reduzidos............: ",L"Bytes reduced...............: "},
    {L"Tema escuro",L"Dark mode"},

    {L"Manter configurações",L"Keep settings"},
    {L"Aguardando progresso do UPX…",L"Waiting for UPX progress…"},
    {L"Configurações padrão restauradas, incluindo as opções avançadas.",L"Default settings restored, including advanced options."},
    {L"Não foi possível carregar as configurações: ",L"Could not load settings: "},
    {L"Não foi possível habilitar o arraste elevado. Use Adicionar arquivos/diretório.",L"Could not enable elevated file drops. Use Add files/folder."},

    {L"Lote: ",L"Batch: "},
    {L" arquivos | ",L" files | "},
    {L"Descompressão (%)",L"Decompression (%)"},
    {L"Exatidão (--exact; não suporta PE)",L"Exact (--exact; PE unsupported)"},
    {L"--exact é para compressão; o UPX 5.2.1 não o suporta em Windows PE.",L"--exact applies to compression; UPX 5.2.1 does not support it for Windows PE."},
    {L"--exact não pode ser combinado com remover overlay.",L"--exact cannot be combined with stripping the overlay."},
    {L"O UPX 5.2.1 não suporta --exact para arquivos Windows PE. Desmarque Exatidão nas Opções Avançadas para processar este lote.",L"UPX 5.2.1 does not support --exact for Windows PE files. Uncheck Exact in Advanced options to process this batch."},
    {L"Arquivo;Status;Progresso;Antes (bytes);Depois (bytes);Redução (bytes);Ratio (%);",L"File;Status;Progress;Before (bytes);After (bytes);Reduction (bytes);Ratio (%);"},
    {L";Formato;Extensão;Caminho\r\n",L";Format;Extension;Path\r\n"},

    {L"Falha na leitura do progresso; consulte o resultado do arquivo.",L"Progress output could not be read; check the file result."},
    {L" (UPX)",L" (UPX)"},
    {L" (estimado)",L" (estimated)"},
    {L"Calibrando…",L"Calibrating…"},
    {L"Lote estimado: ",L"Estimated batch: "},
    {L"Tempo restante estimado: ",L"Estimated time remaining: "},
    {L"Tempo restante: recalculando…",L"Time remaining: recalculating…"},
    {L"Calibrando pelo primeiro arquivo concluído…",L"Calibrating from the first completed file…"},
    {L" | Etapa UPX (Geral): ",L" | UPX stage (Overall): "},
    {L"Salvar perfil",L"Save profile"},
    {L"Carregar perfil",L"Load profile"},
    {L"Salvar perfil…",L"Save profile…"},
    {L"Carregar perfil…",L"Load profile…"},
    {L"Perfil salvo.",L"Profile saved."},
    {L"Perfil carregado.",L"Profile loaded."},
    {L"Não foi possível salvar/carregar o perfil: ",L"Could not save/load the profile: "},
    {L"Ratio (%)",L"Ratio (%)"},
    {L"Compressão (%)",L"Compression (%)"},
    {L"Extensão",L"Extension"},
    {L"Ratio = Depois / Antes × 100. Compressão = 100 − Ratio. Clique no cabeçalho para ordenar.",L"Ratio = After / Before × 100. Compression = 100 − Ratio. Click a column header to sort."},
    {L"Arquivo;Status;Progresso;Antes (bytes);Depois (bytes);Redução (bytes);Ratio (%);Compressão (%);Formato;Extensão;Caminho\r\n",L"File;Status;Progress;Before (bytes);After (bytes);Reduction (bytes);Ratio (%);Compression (%);Format;Extension;Path\r\n"},

    {L"Na fila",L"Queued"},
    {L"Erro do Windows",L"Windows error"},
    {L"Clique em Listar arquivos para aplicar as origens e extensões.",L"Click List files to apply the sources and extensions."},
    {L"Adicionar diretório",L"Add directory"},
    {L"Adicione arquivos ou diretórios.",L"Add files or directories."},
    {L"Informe as extensões, separadas por ponto e vírgula, ou * para todos.",L"Enter extensions separated by semicolons, or * for all files."},
    {L"Procurando arquivos…",L"Searching for files…"},
    {L"Não foi possível ler: ",L"Could not read: "},
    {L"Link ignorado: ",L"Link skipped: "},
    {L"Erro ao obter tamanho: ",L"Could not get file size: "},
    {L"Origem indisponível: ",L"Source unavailable: "},
    {L"Não foi possível listar: ",L"Could not list: "},
    {L"Falha na leitura do diretório: ",L"Failed to read directory: "},
    {L"Busca interrompida. A lista contém apenas os arquivos encontrados até agora.",L"Search stopped. Only files found so far are listed."},
    {L"Busca concluída.",L"Search complete."},
    {L"Em Opções avançadas, informe um ID de filtro válido (0 a 255 ou hexadecimal).",L"Enter a valid filter ID (0 to 255 or hexadecimal) in Advanced options."},
    {L"Para Brute, Ultra Brute ou Todos os métodos, escolha algoritmo Automático ou Sem LZMA. Para fixar um algoritmo, use Padrão, níveis 1–9 ou Best.",L"For Brute, Ultra Brute or All methods, choose Automatic or No LZMA. To select a fixed algorithm, use Default, levels 1–9 or Best."},
    {L"Brute e Ultra Brute pesquisam filtros. Selecione filtro Automático ou Todos os filtros.",L"Brute and Ultra Brute search filters. Select Automatic or All filters."},
    {L"Selecione o arquivo upx.exe no campo UPX.",L"Select upx.exe in the UPX field."},
    {L"Marque pelo menos um arquivo na lista.",L"Check at least one file in the list."},
    {L"Aguardando lote",L"Waiting for batch"},
    {L"Processando…",L"Processing…"},
    {L"Processando",L"Processing"},
    {L"Em andamento",L"In progress"},
    {L"Comprimido",L"Compressed"},
    {L"Descomprimido",L"Decompressed"},
    {L"Teste OK",L"Test OK"},
    {L"Consultado",L"Listed"},
    {L"Erro / não processado",L"Error / not processed"},
    {L"Falhou",L"Failed"},
    {L"Código de saída: ",L"Exit code: "},
    {L"Erro",L"Error"},
    {L"Concluídos: ",L"Completed: "},
    {L"Windows PE — Padrão não envia opção e usa a decisão do UPX.",L"Windows PE — Default leaves the choice to UPX."},
    {L"Ícones",L"Icons"},
    {L"Padrão do UPX",L"UPX default"},
    {L"Não comprimir ícones (0)",L"Do not compress icons (0)"},
    {L"Preservar o primeiro ícone (1)",L"Keep the first icon (1)"},
    {L"Preservar o primeiro diretório (2)",L"Keep the first icon directory (2)"},
    {L"Comprimir todos os ícones (3)",L"Compress all icons (3)"},
    {L"Exportações",L"Exports"},
    {L"Não comprimir (0)",L"Do not compress (0)"},
    {L"Comprimir (1)",L"Compress (1)"},
    {L"Recursos",L"Resources"},
    {L"Não comprimir recursos",L"Do not compress resources"},
    {L"Relocações PE",L"PE relocations"},
    {L"Preservar (0)",L"Keep (0)"},
    {L"Remover quando permitido (1)",L"Strip when allowed (1)"},
    {L"Copiar",L"Copy"},
    {L"Não processar arquivos com overlay",L"Skip files with an overlay"},
    {L"Remover — pode inutilizar o programa",L"Strip — may make the program unusable"},
    {L"Preservar recursos (lista)",L"Keep resources (list)"},
    {L"ID de filtro personalizado",L"Custom filter ID"},
    {L"Usado quando Filtro = ID personalizado.",L"Used when Filter = Custom ID."},
    {L"Todos os métodos (--all-methods)",L"All methods (--all-methods)"},
    {L"Exigir descompressão exata (--exact)",L"Require exact decompression (--exact)"},
    {L"Forçar compressão (--force)",L"Force compression (--force)"},
    {L"Não preservar data (--no-time)",L"Do not preserve timestamps (--no-time)"},
    {L"Outros formatos — ative somente para arquivos do formato correspondente.",L"Other formats — enable only for files of the matching format."},
    {L"DOS: compatibilidade 8086",L"DOS: 8086 compatibility"},
    {L"DOS EXE: sem relocações",L"DOS EXE: no relocations"},
    {L"DJGPP: saída COFF",L"DJGPP: COFF output"},
    {L"Watcom: saída LE",L"Watcom: LE output"},
    {L"PlayStation: 8 bits",L"PlayStation: 8-bit"},
    {L"PlayStation: RAM de 8 MiB",L"PlayStation: 8 MiB RAM"},
    {L"PlayStation: somente boot",L"PlayStation: boot only"},
    {L"PlayStation: não alinhar",L"PlayStation: no alignment"},
    {L"ELF: preservar build ID",L"ELF: preserve build ID"},
    {L"O suporte depende do formato e da versão do UPX; recusas aparecem no log.",L"Support depends on the format and UPX version; errors appear in the log."},
    {L"Restaurar padrões",L"Restore defaults"},
    {L"Cancelar",L"Cancel"},
    {L"Aplicar",L"Apply"},
    {L"Opções avançadas",L"Advanced options"},
    {L"Não foi possível salvar as preferências em AppData.",L"Could not save preferences in AppData."},
    {L"Não foi possível gravar o relatório.",L"Could not save the report."},
    {L"Relatório salvo.",L"Report saved."},
    {L"Falha ao concluir a gravação do relatório.",L"Failed to finish saving the report."},
    {L"Localizar…",L"Browse…"},
    {L"Adicionar arquivos…",L"Add files…"},
    {L"Adicionar diretório…",L"Add directory…"},
    {L"Ou arraste arquivos e pastas para esta janela.",L"Or drag files and folders into this window."},
    {L"Subdiretórios",L"Subdirectories"},
    {L"Remover origem",L"Remove source"},
    {L"Limpar lista",L"Clear list"},
    {L"Extensões",L"Extensions"},
    {L"Listar arquivos",L"List files"},
    {L"Nível / estratégia",L"Level / strategy"},
    {L"Algoritmo",L"Algorithm"},
    {L"Filtro",L"Filter"},
    {L"1 — Mais rápido",L"1 — Fastest"},
    {L"9 — Maior compressão",L"9 — Higher compression"},
    {L"Automático",L"Automatic"},
    {L"Sem LZMA (--no-lzma)",L"No LZMA (--no-lzma)"},
    {L"Todos os filtros",L"All filters"},
    {L"Sem filtro",L"No filter"},
    {L"ID personalizado (avançado)",L"Custom ID (advanced)"},
    {L"Realizar backup",L"Back up"},
    {L"Opções avançadas…",L"Advanced options…"},
    {L"Ratio = comprimido / original. Extensão seleciona candidatos; o UPX verifica o formato real.",L"Ratio = compressed / original. Extensions select candidates; UPX checks the actual format."},
    {L"Comprimir",L"Compress"},
    {L"Descomprimir",L"Decompress"},
    {L"Testar integridade",L"Test integrity"},
    {L"Consultar (UPX -l)",L"List (UPX -l)"},
    {L"Iniciar",L"Start"},
    {L"Parar após atual",L"Stop after current"},
    {L"Marcar todos",L"Check all"},
    {L"Desmarcar",L"Uncheck all"},
    {L"Exportar…",L"Export…"},
    {L"Ajuda UPX",L"UPX help"},
    {L"Sobre",L"About"},
    {L"Arquivo",L"File"},
    {L"Progresso",L"Progress"},
    {L"Antes (bytes)",L"Before (bytes)"},
    {L"Depois (bytes)",L"After (bytes)"},
    {L"Original UPX",L"UPX original"},
    {L"Comprimido UPX",L"UPX compressed"},
    {L"Economia",L"Savings"},
    {L"Formato",L"Format"},
    {L"Caminho completo",L"Full path"},
    {L"Adicione as origens e clique em Listar arquivos.",L"Add sources and click List files."},
    {L"Progresso do arquivo via UPX; total proporcional ao tamanho dos arquivos.",L"File progress from UPX; overall progress weighted by file size."},
    {L"Parada solicitada. Aguardando o arquivo atual terminar…",L"Stop requested. Waiting for the current file to finish…"},
    {L"Selecione o upx.exe.",L"Select upx.exe."},
    {L"Ajuda do UPX exibida no log.",L"UPX help is shown in the log."},
    {L" arquivo(s). Marque os desejados e clique em Iniciar.",L" file(s). Check the files you want and click Start."},
    {L"Progresso geral: ",L"Overall progress: "},
    {L"% (etapa UPX)",L"% (UPX stage)"},
    {L"Não iniciado",L"Not started"},
    {L"A janela fechará quando o arquivo atual terminar.",L"The window will close when the current file finishes."},
    {L"Não foi possível criar um nome de backup livre.",L"Could not create an unused backup name."},
    {L"Arquivo indisponível ou transformado em link/diretório. Liste novamente.",L"File unavailable or changed into a link/directory. List files again."},
    {L"A aplicação e o UPX em uso não podem ser processados.",L"The running application and UPX cannot be processed."},
    {L" | Sucessos: ",L" | Successful: "},
    {L" | Erros: ",L" | Errors: "},
    {L" | Lote interrompido.",L" | Batch stopped."},
    {L"\r\n===== Novo lote =====\r\n",L"\r\n===== New batch =====\r\n"},
    {L"\r\nArquivo: ",L"\r\nFile: "},
    {L" \"arquivo\"",L" \"file\""},
    {L"UPX GUI 1.0.40\r\nInterface nativa C++ / Windows x64\r\n\r\nCopyright © 2026 Caio Fonseca.\r\nTodos os direitos reservados.\r\n\r\nUPX é um projeto independente de Markus Oberhumer,\r\nLaszlo Molnar e John Reiser. Licenças na pasta UPX-licencas.",L"UPX GUI 1.0.40\r\nNative C++ interface / Windows x64\r\n\r\nCopyright © 2026 Caio Fonseca.\r\nAll rights reserved.\r\n\r\nUPX is an independent project by Markus Oberhumer,\r\nLaszlo Molnar and John Reiser. See the UPX-licencas folder for licenses."},
    {L"Arquivo;Status;Progresso;Antes (bytes);Depois (bytes);Original UPX (bytes);Comprimido UPX (bytes);Ratio (%);Economia (%);Formato;Caminho\r\n",L"File;Status;Progress;Before (bytes);After (bytes);UPX original (bytes);UPX compressed (bytes);Ratio (%);Savings (%);Format;Path\r\n"},
    {L"Backups…",L"Backups…"},
    {L"Restaurar backups",L"Restore backups"},
    {L"Apagar backups",L"Delete backups"},
    {L"Excluir os arquivos atuais e restaurar os backups dos itens marcados?",L"Delete the current files and restore backups for checked items?"},
    {L"Apagar todos os backups dos itens marcados?",L"Delete all backups for checked items?"},
    {L" arquivo(s).",L" file(s)."},
    {L"Backup não encontrado.",L"Backup not found."},
    {L"Restaurando: ",L"Restoring: "},
    {L"Backup restaurado",L"Backup restored"},
    {L"Backup apagado: ",L"Backup deleted: "},
    {L"Backups apagados",L"Backups deleted"},
    {L"Falha nos backups",L"Backup operation failed"},
    {L"Backups apagados: ",L"Backups deleted: "},
    {L"Arquivos processados (total)",L"Files processed (total)"},
    {L"Arquivos processados (sucesso)",L"Files processed (success)"},
    {L"Arquivos processados (falha)",L"Files processed (failed)"},
    {L"Bytes total",L"Total bytes"},
    {L"Percentual de bytes processados",L"Percentage of bytes processed"},
    {L"Percentual de redução",L"Reduction percentage"},
    {L"Bytes não processados",L"Unprocessed bytes"},
    {L"Bytes processados (sucesso)",L"Processed bytes (success)"},
    {L"Bytes reduzidos",L"Bytes reduced"},
    {L"Perfis…",L"Profiles…"},
    {L"Limpar log",L"Clear log"},
    {L"Razão de sucesso (%)",L"Success rate (%)"},
    {L"Bytes processados (total)",L"Bytes processed (total)"},
    {L"Bytes processados (falha)",L"Bytes processed (failed)"},
    {L"Bytes resultantes",L"Resulting bytes"},
    {L"Bytes processados - sucesso (%)",L"Bytes processed - success (%)"},
    {L"Bytes processados - falha (%)",L"Bytes processed - failed (%)"},
    {L"Bytes resultantes (%)",L"Resulting bytes (%)"},
    {L"Bytes reduzidos (%)",L"Bytes reduced (%)"},
    {L"Diferença (bytes)",L"Difference (bytes)"},
    {L"Diferença (%)",L"Difference (%)"},
    {L"Arquivo;Status;Progresso;Antes (bytes);Depois (bytes);Diferença (bytes);Ratio (%);",L"File;Status;Progress;Before (bytes);After (bytes);Difference (bytes);Ratio (%);"},
};
#include "translations.hpp"
inline constexpr const wchar_t* contextCatalog[][9]={
    {
        L"Menu contexto",
        L"Context menu",
        L"Menú contextual",
        L"Menu contestuale",
        L"Kontextmenü",
        L"Menu contextuel",
        L"Контекстное меню",
        L"右键菜单",
        L"संदर्भ मेनू"
    },
    {
        L"Adicionar à lista",
        L"Add to list",
        L"Añadir a la lista",
        L"Aggiungi all'elenco",
        L"Zur Liste hinzufügen",
        L"Ajouter à la liste",
        L"Добавить в список",
        L"添加到列表",
        L"सूची में जोड़ें"
    },
    {
        L"Não foi possível registrar o menu de contexto.",
        L"Could not register the context menu.",
        L"No se pudo registrar el menú contextual.",
        L"Impossibile registrare il menu contestuale.",
        L"Kontextmenü konnte nicht registriert werden.",
        L"Impossible d'enregistrer le menu contextuel.",
        L"Не удалось зарегистрировать контекстное меню.",
        L"无法注册右键菜单。",
        L"संदर्भ मेनू पंजीकृत नहीं किया जा सका।"
    },
    {
        L"Deseja criar backup antes de alterar os arquivos selecionados?",
        L"Create backup before modifying the selected files?",
        L"¿Desea crear una copia de seguridad antes de modificar los archivos seleccionados?",
        L"Creare un backup prima di modificare i file selezionati?",
        L"Vor dem Ändern der ausgewählten Dateien ein Backup erstellen?",
        L"Créer une sauvegarde avant de modifier les fichiers sélectionnés ?",
        L"Создать резервную копию перед изменением выбранных файлов?",
        L"在修改所选文件之前是否创建备份？",
        L"क्या चयनित फ़ाइलों को बदलने से पहले बैकअप बनाना चाहते हैं?"
    }
};
inline int language=0;
inline constexpr const char* codes[]={"pt-BR","en-GB","es-ES","it-IT","de-DE","fr-FR","ru-RU","zh-CN","hi-IN"};
inline constexpr const wchar_t* names[]={L"Português (Brasil)",L"English",L"Español",L"Italiano",L"Deutsch",L"Français",L"Русский",L"简体中文",L"हिन्दी"};
inline constexpr unsigned short localeIds[]={0x0416,0x0809,0x0c0a,0x0410,0x0407,0x040c,0x0419,0x0804,0x0439};
inline int active(){return language>=2?language:english?1:0;}
inline void setLanguage(int id){language=std::clamp(id,0,8);english=language!=0;}
inline int fromCode(const std::string& code){for(int i=0;i<9;++i)if(code==codes[i])return i;return -1;}
inline const wchar_t* translated(size_t index,int lang){return lang==0?catalog[index].pt:lang==1?catalog[index].en:extra[index][lang-2];}
static_assert(sizeof(extra)/sizeof(extra[0])==sizeof(catalog)/sizeof(catalog[0]),"Translation catalog mismatch");
inline const std::map<std::wstring_view,size_t>& lookup(){
 static const auto table=[] {std::map<std::wstring_view,size_t> map;
  for(size_t i=0;i<std::size(catalog);++i){map.emplace(catalog[i].pt,i);map.emplace(catalog[i].en,i);}
  for(size_t i=0;i<std::size(catalog);++i)for(int lang=2;lang<9;++lang)map.emplace(translated(i,lang),i);
  return map;
 }();return table;
}
inline std::wstring canonical(const std::wstring& text){auto found=lookup().find(text);return found==lookup().end()?text:catalog[found->second].pt;}
inline const wchar_t* tr(const wchar_t* text){
 std::wstring_view view(text);
 for(const auto& row:contextCatalog)for(int l=0;l<9;++l)if(view==row[l])return row[active()];
 auto found=lookup().find(view);if(found!=lookup().end())return translated(found->second,active());
 if(view.rfind(L"UPX GUI ",0)==0){
  auto slash=view.find(L"\r\n");
  if(slash!=std::wstring_view::npos){
   static std::wstring aboutCache;
   std::wstring_view base=L"UPX GUI 1.0.40\r\nInterface nativa C++ / Windows x64\r\n\r\nCopyright © 2026 Caio Fonseca.\r\nTodos os direitos reservados.\r\n\r\nUPX é um projeto independente de Markus Oberhumer,\r\nLaszlo Molnar e John Reiser. Licenças na pasta UPX-licencas.";
   auto aboutIt=lookup().find(base);
   if(aboutIt!=lookup().end()){
    std::wstring_view trans=translated(aboutIt->second,active());
    auto tSlash=trans.find(L"\r\n");
    if(tSlash!=std::wstring_view::npos){
     aboutCache=std::wstring(view.substr(0,slash))+std::wstring(trans.substr(tSlash));
     return aboutCache.c_str();
    }
   }
  }
 }
 return text;
}
inline std::wstring tr(const std::wstring& text){return tr(text.c_str());}
// Only application status/progress; never paths, user values or raw UPX output.
inline std::wstring status(const std::wstring& text){
 std::wstring out;
 for(size_t pos=0;pos<text.size();){size_t matched=0,index=0;
  for(const auto& pair:lookup()){auto key=pair.first;if(key.size()>matched&&text.compare(pos,key.size(),key)==0){matched=key.size();index=pair.second;}}
  if(matched){out+=translated(index,active());pos+=matched;}else out+=text[pos++];
 }return out;
}
}
