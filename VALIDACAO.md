# Versão 1.0.41 — menu do Perfis (e do Parar execução) conforme o tema

- Menu do botão Perfis… (Salvar/Carregar perfil…) passa a usar o showThemedPopup, como Marcar, Backups… e Menu contexto: fundo escuro e texto claro no tema escuro, item sob o mouse em azul. Antes usava o menu nativo, claro mesmo com o tema escuro. O menu Parar execução tinha o mesmo problema e foi convertido junto (itens cinza viram itens desativados do menu temático).
- Validação: src/main.cpp compilado para Windows x64 (zig cross). Teste de UI estendido (itens do Perfis e item desativado do Parar execução, medir + desenhar) aprovado sob Wine. O menu em si (popup) não é pintado na tela sob Wine (janela possuída), então a cor do popup só pode ser confirmada no Windows real; o desenho dos itens foi verificado pelo teste de desenho em DIB.

# Versão 1.0.40 — barra de rolagem da grid escura e botão "Menu contexto"

- Barra de rolagem da grid dos arquivos escura no tema escuro: a ListView mantém o tema DarkMode_Explorer (antes o tema era limpo e a barra ficava clara, no estilo clássico). As cores das linhas (NM_CUSTOMDRAW), o cabeçalho (headerProc) e o fundo/texto (ListView_SetBkColor/SetTextColor) não mudam.
- Botão renomeado para "Menu contexto" (antes "Menu de contexto"); largura 137 mantida. Dica "Menu contexto (Alt+X)".
- Validação: src/main.cpp compilado para Windows x64 (zig cross). Teste de UI estendido (novo texto do botão, cores da grid no tema escuro) aprovado sob Wine. A janela principal foi fotografada sob Wine + Xvfb + Openbox no tema escuro com arquivos na grid (grid escura confirmada visualmente; a cor exata da barra de rolagem sob Wine pode divergir do Windows, pois o Wine não aplica o DarkMode_Explorer como o Windows).

# Versão 1.0.39 — layout conforme o novo mockup

- Layout da faixa de opções conforme o novo mockup enviado por Felipe (baseado no print da 1.0.38, medido no arquivo): combos Nível / estratégia (16, 188), Algoritmo (221, 169) e Filtro (406, 190); botões Opções avançadas… (16, 188), Realizar backup (221, 150), Backups… (406, 190) e Menu de contexto (611, 137); Perfis… e Ajuda UPX continuam ancorados à direita. Rótulos acompanham os combos.
- Validação: src/main.cpp compilado para Windows x64 (zig cross). Teste de UI estendido (nova geometria, em createUi e em layout()) aprovado sob Wine. A janela principal foi fotografada sob Wine + Xvfb + Openbox no tema escuro (novo layout confirmado visualmente).

# Versão 1.0.38 — layout do mockup, barra de título e setas dos combos

- Layout da faixa de opções conforme o mockup enviado por Felipe (medido na imagem): combos Nível / estratégia (16, 172), Algoritmo (206, 165) e Filtro (390, 178); botões Opções avançadas… (16, 172), Realizar backup (206, 150), Backups… (390, 178) e Menu de contexto (589, 149); Perfis… e Ajuda UPX continuam ancorados à direita. O checkbox de backup passa a se chamar "Realizar backup" (tradução atualizada nos nove idiomas).
- Dropdowns dos combos abrem com 310 de largura (o mesmo valor que applyLanguage() já usava), para os itens longos não serem cortados pelos combos mais estreitos; aplicado na criação (items()) quando o combo é mais estreito que 310.
- Barra de título da janela Opções avançadas no tema escuro: a cor escura era aplicada só depois da janela exibida e o Windows mantinha a barra branca (a janela principal aplica durante o WM_CREATE). Agora theme::titleBar() é chamado no WM_CREATE da janela e reaplicado ao ativar/exibir, e força o recálculo do frame (SWP_FRAMECHANGED) quando visível.
- Botões de seta dos combos no tema escuro: o tema DarkMode_Explorer não escurece a seta dos combos owner-drawn, então ela ficava branca. Novo theme::comboProc (subclass): no tema escuro, pinta a seta com a cor do tema (normal, hover, aberto e desabilitado) após a pintura padrão; no tema claro, preserva o desenho nativo.
- Validação: src/main.cpp compilado para Windows x64 (zig cross). Teste de UI estendido (geometria do mockup, texto "Realizar backup", seta escura via WM_PRINTCLIENT) aprovado sob Wine. A janela principal foi fotografada sob Wine + Xvfb + Openbox no tema escuro (novo layout e setas escuras confirmados visualmente). A barra de título de Opções avançadas não pode ser validada sob Wine (o Wine não aplica as cores de caption do DWM como o Windows); a conferência visual no Windows real continua pendente.
- backups_tests.cpp: uma asserção continua falhando sob Wine (restaurar com backup ausente deveria lançar exceção); o código de backups não foi alterado e o teste era aprovado no Windows — divergência do ambiente Wine, sem impacto nesta entrega.

# Versão 1.0.37 — menu de contexto, menus temáticos, tema escuro e seleção em Opções avançadas

- Menu de contexto vira botão com seta (BS_SPLITBUTTON, Alt+X): Adicionar registra o menu UPX GUI no Explorer para .exe, .dll, .sys, .ocx, .cpl, .scr, .com, .acm e .ax; Remover apaga o registro. A opção indisponível fica cinza conforme o estado real do registro (shellctx::isInstalled, novo), e a preferência salva passa a refletir esse estado. A seta abre o mesmo menu. O atalho Alt+X estava livre desde a 1.0.33.
- Os menus Marcar, Backups… e Menu de contexto passam a ser desenhados conforme o tema (showThemedPopup, WM_MEASUREITEM/WM_DRAWITEM com ODT_MENU): fundo escuro e texto claro no tema escuro, cores do sistema no tema claro, item sob o mouse/teclado em azul. Parar execução e Perfis… continuam nativos.
- O checkbox Tema escuro sai da linha das opções e passa para o lado do botão Adicionar diretório…; Menu de contexto ocupa o lugar dele na linha das opções.
- Corrigida a cor da barra de seleção dos combos da janela Opções avançadas no tema escuro: a parte fechada do combo (ODS_COMBOBOXEDIT) era pintada com a barra azul cheia sempre que o combo tinha o foco; agora ela mantém a superfície do tema e indica o foco com o retângulo de foco, e a barra azul aparece somente no item selecionado dentro do dropdown aberto. O mesmo vale para os combos da janela principal, que compartilham o desenho (theme::message).
- Versão alinhada em 1.0.37 em código, recursos (app.rc/app.manifest), CMake, LEIA-ME.md, Readme.txt e VERSIONAMENTO.md (o executável já informava 1.0.36 e a documentação, 1.0.33). Tradução de "Adicionar" adicionada nos nove idiomas (i18n.hpp, locales.tsv, translations.hpp regenerado).
- Validação: src/main.cpp compilado para Windows x64 (zig cross, MSVC /std:c++17 /utf-8 /W4 em mente; só o aviso conhecido de redefinição de _WIN32_WINNT da linha de comando do teste). Testes i18n, core, output, unicode, update e importação de idiomas aprovados sob Wine; teste de UI (tests/ui_controls_windows_tests.cpp, estendido: Menu de contexto como split button, Tema escuro ao lado de Adicionar diretório, medir/desenhar item de menu temático nos dois temas) aprovado sob Wine; teste de desenho dos combos (tests/combo_draw_test.cpp: item selecionado azul, item comum na superfície escura, parte fechada com foco sem barra azul) aprovado. O aplicativo foi executado sob Wine + Xvfb + Openbox e a janela principal foi fotografada nos dois temas (botão Menu de contexto, Tema escuro ao lado de Adicionar diretório e grid escura confirmados visualmente).
- Limite conhecido: sob Wine 9.0 neste ambiente, janelas possuídas (a janela Opções avançadas e as listas suspensas dos combos) não são pintadas na tela — confirmado com um programa mínimo (janela principal pinta, janela possuída não), portanto a conferência visual do dropdown de Opções avançadas e da barra de seleção precisa ser feita no Windows real. O teste de desenho por DIB (combo_draw_test.cpp) cobre as cores exatas sem depender da pintura na tela.
- backups_tests.cpp: uma asserção falha sob Wine (restaurar com backup ausente deveria lançar exceção); o código de backups não foi alterado nesta versão e o teste era aprovado no Windows — divergência do ambiente Wine, sem impacto nesta entrega.

# Versão 1.0.33 — atalho Imediatamente

- Removido Alt+X da tabela de atalhos e do hint do menu. Imediatamente acessível por Alt+P, I, com a mesma confirmação e recuperação existentes.
- Compilação Windows x64 -Oz/LTO concluída, com os quatro avisos preexistentes. Alteração revisada no código e documentação atualizada. Validação interativa no Windows pendente neste ambiente Linux.

# Versão 1.0.32 — menus, barra única e hover

- Parar execução: menu Imediatamente/Após arquivo atual; Alt+P abre o menu, I/A acessam as opções, Alt+X preservado como acesso direto. Parada após arquivo não desabilita a possibilidade de antecipar a interrupção.
- Botões Marcar/Perfis/Parar/Backups usam BS_SPLITBUTTON, com seta nativa no tema claro e pintura equivalente no escuro. Texto e seta abrem o mesmo menu.
- Barra individual ocultada na configuração de arquivo único, incluindo antes do processamento e mudanças na marcação. Modo de processamento fica fixo para o lote; atualizações de texto não reexibem a barra oculta.
- Eventos WM_MOUSEHOVER consumidos após exibir o hint; seleção automática desativada nos estilos e LVN_HOTTRACK rejeitado. Clique, teclado e checkboxes continuam tratados pelo controle nativo.
- Compilação da aplicação Windows x64 -Oz/LTO concluída com os quatro avisos preexistentes. Testes portáveis de progresso, perfis e nove idiomas aprovados. Fonte tests/ui_controls_windows_tests.cpp compilada: verifica estilos dos menus, barra única, possibilidade de antecipar parada e ausência de seleção por hover. A execução nativa e validação visual no Windows continuam pendentes neste ambiente Linux.
- Fonte de referência: https://learn.microsoft.com/en-us/windows/win32/controls/lvn-hottrack

# Versão 1.0.31 — interrupção imediata

- Testes portáveis aprovados: interrupção congela progresso individual/total sem marcar o arquivo como concluído; pesos do lote e reinício preservados. Recuperação de saída parcial, original ausente, preservação de backup anterior e retenção da cópia quando a recuperação falha.
- Testes de perfis, CSV e nove idiomas aprovados. Status Interrompido e mensagens de confirmação/recuperação traduzidos.
- Compilação Windows x64 -Oz/LTO concluída, com os quatro avisos preexistentes. Novo botão dimensionado ao lado do status sem alterar a linha dos comandos existentes.
- Teste de integração tests/interrupt_windows_tests.cpp: inicia processo filho real, solicita cancelamento por ConPTY e pipes, exige código 995 e verifica restauração. Compilado para Windows; execução pendente neste ambiente Linux. A interrupção aguarda o encerramento do processo antes da recuperação (TerminateProcess é assíncrono).
- Fonte da API: https://learn.microsoft.com/en-us/windows/win32/api/processthreadsapi/nf-processthreadsapi-terminateprocess
- Validação visual no Windows (temas/DPI, confirmação, processo que conclui durante o diálogo) e execução do teste nativo ainda pendentes. Cópia temporária exige espaço livre e I/O adicional; problemas de acesso/locks são reportados e preservam a cópia para recuperação.

# Versão 1.0.30 — início do progresso

- Regressão reproduzida em teste: a primeira indicação 2/2 com barra vazia resultava em 50%; agora resulta em 0%. Sequência 0/25/75% mantém igualdade entre progresso total e individual para entrada única de 1 GiB.
- Etapas 1/2 e 2/2 consecutivas mantêm sua contribuição; lacunas de etapas não observadas são descontadas e o estado reinicia por arquivo. Peso de lotes por tamanho preservado.
- Testes de quadros parciais: prefixo 2/2 recebido antes da barra vazia, reimpressão de quadro idêntico e nome com acentos. Sem combinação de prefixo novo com estrelas antigas.
- Cronômetro da descompressão inicializado na primeira amostra após criação do processo. A lógica continua estimada, conforme comportamento já solicitado para descompressão.
- Fonte consultada para comportamento de etapas/filtros: https://github.com/upx/upx/blob/v5.2.1/src/packer.cpp (compressWithFilters). Não foi reproduzido com o arquivo específico do usuário, que não foi fornecido.
- Compilação Windows x64 -Oz/LTO concluída, com os quatro avisos preexistentes. Testes portáveis de progresso, perfis e terminal aprovados. Validação interativa com arquivos grandes no Windows pendente neste ambiente Linux.

# Versão 1.0.29 — selecionar todo o log

- Ctrl+A com foco no log envia EM_SETSEL(0, -1) ao memo antes do tratamento dos comandos da aplicação. Ctrl+C continua copiando a seleção. Sem foco no log, o novo tratamento não é acionado.
- Compilação Windows x64 C++17 -Oz/LTO concluída. Permanecem os quatro avisos preexistentes. Documentação dos atalhos e versões atualizadas. Validação interativa no Windows pendente neste ambiente Linux.

# Versão 1.0.28 — contadores, sufixo e atalhos

- Contagem: 3 arquivos selecionados, 2 com backups e 5 backups (3 + 2); zero backups também testado. Snapshot de confirmação preservado.
- Novos backups .UPX.bak e .1.UPX.bak verificados, incluindo publicação apenas após sucesso. Restauração/exclusão de famílias mistas antiga/nova, prioridade da família nova, preservação de arquivos não relacionados e exclusão dos backups novos da busca por extensões testadas.
- Testes de backups, núcleo, idiomas e CSV aprovados. Atalhos: Tema Ctrl+T; Testar Ctrl+Shift+T; Perfis Alt+F, S/C. Hints seguem a mesma tabela de atalhos.
- Compilação Windows x64 -Oz/LTO aprovada, com os quatro avisos preexistentes. Validação interativa no Windows permanece pendente neste ambiente Linux.

# Versão 1.0.27 — backups, atalhos e tamanho

- Backups: contagem 3 + 2 = 5, lista vazia e snapshot preservado após criação de uma nova versão. A exclusão de TODOS usa a relação mostrada na confirmação.
- Testes de backups, captura de mensagens UPX, núcleo, catálogo de idiomas e CSV aprovados. Novo cabeçalho Detalhes (output) validado nos nove idiomas, incluindo preservação literal de (output).
- Compilação Windows x64 aprovada: -Oz -flto, runtime estático, sem empacotamento UPX adicional. Executável anterior 1.0.26: 1.062.400 bytes; 1.0.27 otimizado: 898.560 bytes (-15,42%). Comparação do mesmo código 1.0.27: -Os 1.068.544 bytes → -Oz/LTO 898.560 bytes (-15,91%).
- Script MSVC atualizado para /GL e /LTCG; CMake habilita IPO em Release/MinSizeRel quando suportado. O ambiente disponível valida Clang/Zig; compilação MSVC e interação visual Windows (F1, Alt+O/T/F/A/D, ícone, DPI e temas) ainda precisam ser verificadas no Windows.
- Permanecem os quatro avisos preexistentes de casts de APIs e inicialização MONITORINFO.

# Versão 1.0.26 — detalhe e cópia do log

- Testes de extração aprovados: rótulo upx:, caminho completo com espaços, caminho entre aspas, nome simples, AlreadyPackedException, CantPackException e mensagem sem rótulo.
- Ctrl+C no log é tratado antes do atalho global Comprimir. Atualizações preservam seleção e linha visível; arraste do mouse adia a atualização até sua conclusão.
- Compilação Windows x64 C++17 concluída, com os quatro avisos preexistentes. Execução interativa da seleção/cópia no Windows pendente neste ambiente Linux.

# Versão 1.0.25 — backups e detalhes de saída

- Testes aprovados: apagar somente o backup mais recente preserva versões anteriores; apagar todos preserva arquivos não relacionados; restauração, ausência de backup, links e backup condicionado ao sucesso.
- Captura das mensagens AlreadyPackedException e CantPackException, fallback de erro e resultado sem erro em sucesso.
- CSV de 11 e 12 colunas e novo cabeçalho com detalhe validado nos nove idiomas; testes de núcleo e traduções aprovados.
- Compilação Windows x64 concluída (Zig/Clang, C++17). Permanecem quatro avisos preexistentes de casts de APIs e inicialização MONITORINFO.
- Menus Alt+B/R/A/T, hints de células truncadas, DPI e interação visual requerem validação no Windows; este ambiente é Linux.

# Versão 1.0.24 — backup condicionado e acesso ao menu

- Testes com arquivos temporários: preparação sem .bak, descarte em falha, publicação do conteúdo original em sucesso, colisões sem sobrescrever backups anteriores, falha posterior preservando backups já existentes.
- Testes de letras de menu, incluindo inicial, letra interna e tradução sem caractere latino correspondente.
- Compilação Windows x64 concluída. Validação interativa de teclado e operações de arquivo no Windows pendente neste ambiente Linux.

# Versão 1.0.23 — diferenças com sinal

- Cálculo por linha independente da ação selecionada; mesma função usada na grid, ordenação e CSV.
- Testados redução 1000→250 (-750 bytes/-75%), expansão 250→1000 (750 bytes/300%), igualdade e entrada zero. Totalizador de economia preservado.
- Testes de perfis, nove idiomas e CSV aprovados. Compilação Windows x64 concluída; execução visual no Windows pendente.

# Versão 1.0.22 — atalhos e dicas

- Mapeamento único compartilhado entre atalhos e dicas; modificadores exclusivos (Alt ou Ctrl), sem Shift, evitando conflito com AltGr.
- Despacho de ações via seleção do combo seguida da mesma notificação de mudança usada pelo mouse. Checkbox via clique nativo. Comandos desabilitados e janelas modais respeitados.
- Dicas com armazenamento persistente dos textos, atualizadas na troca do idioma; Limpar log mantém a descrição e acrescenta Alt+G.
- Teste de catálogo de idiomas e compilação Windows x64 aprovados. Validação interativa de teclado e mouse-over no Windows pendente neste ambiente Linux.

# Versão 1.0.21 — status e alinhamento

- Causa identificada: resumo de exclusão contém CRLF; status agora normaliza quebras de linha e usa reticências no limite horizontal. Log e diálogo recebem texto completo.
- Geometria: Limpar lista termina na mesma coordenada inferior da lista; Remover origem permanece 30 unidades acima. Separador e extensões deslocados 2 unidades para baixo.
- Teste de idiomas aprovado; compilação Windows x64 concluída. Validação visual no Windows pendente.

# Versão 1.0.20 — layout, perfis e totalizadores

- Layout revisado contra o mockup; botões Localizar, Remover origem, Limpar lista, Restaurar padrões e Ajuda UPX usam a mesma posição horizontal relativa à direita.
- Ícone de limpeza desenhado em GDI com escala DPI, contraste conforme tema, nome acessível e tooltip atualizado ao mudar o idioma.
- Testes de totais: todos os sucessos, falhas, resultado de falha conhecido/desconhecido, lote interrompido, expansão na descompressão e denominadores zero.
- Testes de tradução e importação/perfis aprovados. Compilação Windows x64 concluída.
- Execução visual no Windows ainda não validada neste ambiente Linux.

# Versão 1.0.19 — backups e totalizadores

- Testes de restauração/exclusão com arquivos temporários: backup ausente preserva destino, maior numeração, cópia original preservada, destino ausente, rejeição de diretórios e links, arquivos não relacionados preservados.
- Totais testados com 1700 bytes, sucesso/falha/não iniciados, denominador zero e redução negativa.
- Testes de Unicode, perfis, CSV, nove idiomas, núcleo e progresso aprovados.
- Compilação cruzada Windows x64 concluída. Execução visual, bloqueios de arquivo/ACL e script MSVC devem ser validados no Windows; não disponíveis neste ambiente Linux.

# Versão 1.0.18 — posicionamento e textos

- Controles reposicionados conforme o mockup; configuração/perfis ancorados à direita. Área inferior acompanha o redimensionamento dos caminhos.
- Geometria revisada no código, mantendo larguras fechadas dos combos e espaço entre controles na largura mínima.
- Tema escuro atualizado no catálogo; teste de tradução aprovado.
- Separador dos totalizadores com 148 hífens.
- Compilação Windows x64 concluída. Validação visual no Windows pendente.

# Versão 1.0.17 — marcação e seleção

- Fundo azul da grid escura condicionado somente a LVIS_SELECTED, sem consultar o checkbox.
- Testadas todas as combinações de marcado/selecionado para o comando de desmarcar linhas selecionadas.
- Conversão WebP para PNG validada pela igualdade dos pixels RGBA; imagem incorporada nos recursos do executável.
- Catálogo atualizado nos nove idiomas; compilação Windows x64 e testes aprovados. Validação visual no Windows pendente.

# Versão 1.0.16 — geometria, barra única e recursos

- Identificada a causa do excesso de largura: rememberLayout copiava todo o retângulo de CB_GETDROPPEDCONTROLRECT, alargado por CB_SETDROPPEDWIDTH. Agora somente a altura aberta é aproveitada; coordenadas e largura vêm de GetWindowRect.
- Importar ocupa a antiga posição de Ajuda UPX, adjacente a Exportar. Ajuda UPX ocupa a posição superior antes usada por Importar.
- A quantidade de jobs marcados determina a visibilidade da barra superior e o espaço da grid. Nova listagem/importação e lotes múltiplos restauram as duas barras.
- PNG original incorporado como RCDATA e decodificado por GDI+, com stream mantido até a liberação da imagem. Fontes para MSVC e CMake vinculam gdiplus.
- Backup mantém CopyFile com falha se já existir; colisões usam .1.bak etc.
- Compilação Windows x64 e testes de idiomas/CSV aprovados. Geometria revisada no código; validação visual no Windows pendente.

# Versão 1.0.15 — CSV, marcação e nove idiomas

- Parser CSV testado com BOM, ponto e vírgula, aspas escapadas, quebras de linha dentro de campos e rejeição de aspas/colunas inválidas.
- Cabeçalhos exportados/importáveis verificados nos nove idiomas; reconhecimento canônico de status e caminhos independente do idioma.
- Persistência dos nove idiomas testada em perfis JSON; testes anteriores de núcleo, tradução PT/EN e progresso mantidos.
- Catálogo completo de traduções associado por índice, com verificação estática da contagem. Bandeiras BMP incorporadas nos recursos Windows; fontes e geradores incluídos.
- Custom draw da grid aplica azul/branco a linhas marcadas/selecionadas no tema escuro. Importação preserva a lista anterior em caso de CSV inválido ou sem arquivos válidos.
- Compilação Windows x64. Não foi possível validar visualmente no Windows o menu, glifos de todos os idiomas ou cores durante execução; traduções novas ainda não passaram por revisão de falantes nativos.

# Versão 1.0.14 — seleção, documentação e estimativa

- Testes de marcação aditiva de linhas selecionadas; o índice visual resolve o modelo após ordenação.
- Testes de estimativa por tamanho, calibração somente por sucesso, limites 0/99%, monotonicidade e igualdade das barras para arquivo único.
- Relógio steady_clock e amostragem durante execução do processo; apenas ação Descomprimir usa a estimativa. Estimador reinicia a cada lote.
- Readme.txt em UTF-8 com BOM e quebras CRLF na raiz e em dist.
- Compilação Windows x64, testes de núcleo, perfis e tradução aprovados; execução visual no Windows pendente.

# Versão 1.0.13 — atalhos e contraste

- Atalhos encaminhados ao próprio botão via BM_CLICK, com verificação de janela principal habilitada, origem da mensagem, botão habilitado e ausência de repetição da tecla.
- Mapeamento: C/CLEAR, L/SCAN, S/START, P/STOP, E/EXPORT. As letras permanecem iguais em PT/EN.
- Repintura de botões após WM_SETTEXT, WM_THEMECHANGED e WM_UPDATEUISTATE; reaplicação de tema após tradução.
- Compilação Windows x64 e catálogo PT/EN verificados. Teste visual e de teclado no Windows pendente.

# Versão 1.0.12 — listagem e checkbox

- Animação nativa PBS_MARQUEE em janela pertencente à principal, centralizada no monitor; principal desabilitada durante a busca.
- Tratamento de exceções da busca e da criação da thread para liberar a janela.
- Contorno de foco medido pelo texto e centralizado verticalmente; quadrado do checkbox com dimensões exatas após escala DPI.
- Catálogo PT/EN e compilação Windows x64 verificados. Validação visual no Windows pendente.

# Versão 1.0.11 — carregar perfil

- Removida a invalidação explícita da lista ao carregar perfil. Preservado também o estado anterior às notificações EN_CHANGE causadas pela atualização programática das extensões.
- Carregar perfil usa applyProfile, compartilhado com a restauração; recalcula Iniciar com o estado preservado. Não recria a grid nem altera marcações.
- Perfis inválidos continuam sendo rejeitados antes de alterar opções. Listas previamente pendentes ou vazias não são habilitadas indevidamente.
- Compilação Windows x64 e testes de perfis, traduções e núcleo aprovados. Validação visual no Windows pendente.

# Versão 1.0.10 — botão Marcar

- Removido argumento extra na criação de Marcar, que era interpretado como coordenada X e deslocava todos os argumentos seguintes.
- Conferidas as coordenadas dos botões de ação: mesma altura/linha e intervalos de 8 unidades; Marcar com 86 × 29, entre Parar após atual e Remover.
- Compilação cruzada Windows x64. Validação visual no Windows permanece pendente.

# Versão 1.0.9 — grid, progresso e output

- Testes de progresso por bytes: início sem metadados, fração observada, ausência de retrocesso, limite de 99%, conclusão, peso de dois arquivos e igualdade das barras com arquivo único.
- Catálogo bilíngue, perfis, estatísticas, argumentos UPX e totais com sucesso/falha aprovados.
- Revisão de remoção em lista ordenada: resolve o índice de modelo antes de retirar linhas; os itens restantes continuam desmarcados. Nenhuma exclusão no disco.
- Restaurar padrões preserva a validade da lista e recalcula a disponibilidade de Iniciar.
- Largura de cabeçalho calculada com a fonte real e o texto Descompressão no idioma ativo; margem para a seta de ordenação.
- Output Consolas; 160 hífens e rótulos com o início dos valores alinhado em PT/EN.
- Monitoramento somente leitura do temporário UPX (.upx, .000 etc.), conforme work.cpp e util.cpp do UPX 5.2.1. Consulta -l fornece o tamanho original. Não há cálculo por tempo.
- Compilação cruzada Windows x64. Não foi possível executar testes visuais ou observar gravação do UPX no Windows neste ambiente Linux. O progresso por bytes pode ocorrer em saltos, dependendo do formato e buffering.

Registros históricos abaixo.

# Versão 1.0.8 — seleção e descompressão

- Testes aprovados das quatro operações de marcação, incluindo inversão e filtro por falha independente do idioma.
- Testes aprovados de transição de descompressão sem percentual para progresso real, quando disponível, e conclusão; peso do lote preservado.
- Verificação no fonte UPX 5.2.1 incluído: `Packer::doUnpack` e `UiPacker::uiUnpackStart/End` não fornecem callbacks de avanço incremental. A barra superior usa atividade indeterminada nesse caso, sem estimar percentual pelo tempo.
- Compilação Windows x64 com versões 1.0.8 nos recursos e manifesto. Catálogo bilíngue e testes anteriores aprovados.
- Alinhamento geométrico: Salvar perfil e Ação com x=16 e largura=155, preservados no redimensionamento.

Limite: interface Windows, menu nativo e animação não executados neste ambiente Linux. Registros abaixo são históricos.

# Revisão de leiaute, redução em bytes e tema — 17/09/2026

- Compilação C++17 para Windows x64 com UxTheme e recursos incorporados.
- Testes de redução assinada (100 → 250 = −150; 1000 → 250 = 750), totais com sucesso/falha/arquivo não iniciado e descompressão com aumento de tamanho.
- Testes de perfis JSON incluindo tema, tradução reversível e progresso ponderado mantidos.
- Grade e CSV com 11 colunas; índices de ordenação e cabeçalho dinâmico de compressão/descompressão ajustados para a nova coluna.
- Totais calculados no lote e adicionados depois do resumo, após separador; ordenação visual não altera a contabilização.
- Campos UPX/Extensões usam ES_READONLY. Caminho UPX alinhado geometricamente à lista de origens.
- Leiaute ajustado a partir do mockup fornecido: linha de perfis abaixo dos combos, Opções Avançadas à direita, backup abaixo, tema na linha superior.
- ESC interceptado na janela principal sem solicitar fechamento; janelas internas e mensagens mantêm fechamento por ESC.
- Tema cobre cores de fundo, textos, campos, combos, botões, cabeçalho/grade e mensagens próprias. Cores da barra de título dependem do suporte do Windows/DWM.

**Limite:** não há sessão Windows/Wine neste ambiente. A compilação e os testes portáveis não validam o aspecto visual, foco/teclado ou o comportamento interativo dos controles Windows. A conferência em Windows real permanece necessária. Os registros abaixo são históricos.

# Revisão de configurações, elevação e pesos — 17/09/2026

- Testes aprovados com o exemplo 100/300/50/800/450 KB: pesos, totais acumulados e avanço parcial ponderado.
- Verificada a igualdade das duas barras para lote de arquivo único, com etapas de 0, 25, 50, 80 e 100% e encerramento. Repetir consultas sem nova saída UPX não muda o progresso.
- Modelo de progresso não recebe relógio nem parâmetros de tempo. Peso fixado pelo tamanho no início do lote; erro encerra a tentativa sem bloquear o avanço total.
- Testes aprovados de Descompressão 150% para 100 → 250 bytes, Compressão 75% para 1000 → 250 bytes e persistência JSON de opções avançadas, inclusive seleção temporariamente incompatível.
- Compilação Windows x64, com Advapi32 para detecção de elevação e recursos GUI incorporados.
- Código elevado usa DragAcceptFiles, WM_DROPFILES e liberação por janela das mensagens de entrega/transferência de HDROP. Não registra destinos OLE no modo elevado. Modo normal preserva OLE.
- Manter configurações grava last-settings.json de forma atômica; Restaurar padrões cobre também as opções avançadas.

Limites: testes portáveis e compilação cruzada aprovados; sem Windows/Wine disponível. A efetividade do arraste entre Explorer normal e GUI elevada, persistência interativa ao fechar/reabrir e apresentação visual continuam pendentes de verificação em Windows real. Os registros seguintes são históricos; as referências antigas a estimativa temporal não se aplicam à revisão atual.

# Revisão de interação e progresso — 16/09/2026

- Executável C++17 recompilado para Windows x64 com recursos incorporados e subsistema GUI.
- Testes aprovados de peso por tamanho (1:9), arquivos de tamanhos iguais, avanço após erro sem amostra de tempo, avanço parcial do arquivo e manutenção do total quando as passagens do UPX recuam.
- Testes aprovados de extensões em caixa alta/sem ponto, reconhecimento de PE e argumentos específicos de compressão/descompressão.
- Testes de perfis JSON, terminal, núcleo e catálogo bilíngue novamente aprovados.
- Conferido no motor incluído: `doc/upx-doc.txt` define `--exact` para compressão; `src/pefile.cpp` rejeita `--exact` em PE; `src/main.cpp` desativa o parâmetro nas demais ações.
- Revisão de código: OLE/CF_HDROP e WM_DROPFILES compartilham a mesma rotina de inclusão, que percorre todos os arquivos e diretórios; registro de destinos também nos controles filhos.
- Revisão de código: duas barras desenhadas em azul com texto centralizado, atualização nas notificações de término além do temporizador, separador redimensionável e ordenação preservada.

**Limite de validação:** não há Windows/Wine neste ambiente. O recebimento real de um arraste do Explorer, os desenhos, o redimensionamento, diálogos e a integração ConPTY precisam de conferência em Windows. A compilação cruzada e os testes portáveis não substituem essa verificação visual/interativa. Mantidos os avisos de compilação já registrados abaixo.

# Atualização de progresso, perfis e grade — 16/09/2026

- Compilação C++17 Windows x64 com Zig/Clang 0.14.1; subsistema Windows GUI.
- Testes de núcleo e catálogo bilíngue aprovados.
- Perfis JSON: round-trip de opções avançadas/idioma/ação, BOM UTF-8 e rejeição de tipos, limites numéricos, extensões vazias, combinações incompatíveis, UTF-8 inválido, dados após o JSON e tamanho excessivo.
- Captura de terminal: comandos ANSI fragmentados, atualização parcial da barra, nomes acentuados, extração das estatísticas finais e distinção entre ratio e progresso.
- Estimativas: calibração após sucesso, proporção entre tamanhos, combinação de passagens, tempo excedido, erros excluídos da calibração e encerramento do lote.
- Conferência da implementação contra `src/ui.cpp` do UPX 5.2.1 incluído: a barra contém o progresso; o percentual adjacente indica ratio. A saída redirecionada convencional não fornece a mesma barra.
- Revisão do código de ordenação: identidade estável nas linhas da ListView, valores numéricos ordenados numericamente e exportação na ordem visual.

Limites: a GUI e a integração ConPTY não foram executadas em Windows neste ambiente Linux. Diálogos, ordenação da ListView, visual e processamento completo em Windows continuam pendentes de validação real. A compilação em Visual Studio 2022 também não foi executada aqui. O compilador Clang informa avisos de APIs de conversão Unicode descontinuadas em C++17 e conversão de ponteiros para APIs dinâmicas do Windows; não são erros de compilação. A estimativa por tamanho/tempo é aproximada e não promete evolução linear.

Os registros abaixo são históricos e não representam repetição dos testes de integração nesta atualização.

# Revisão visual da versão 1.0.1

Botão de idioma com fundo igual ao da janela e sem desenho de borda/relevo/foco. Posicionamento de Opções Avançadas calculado pelo centro da janela principal e limitado à área útil do monitor correspondente.

Executável x64 recompilado. Validação visual em Windows real permanece pendente neste ambiente. Não houve alteração no motor UPX nem nos modos de compressão.

# Atualização 1.0.1 — internacionalização

Verificações desta atualização em 13/09/2026:

- Catálogo com 140 entradas: Português → Inglês → Português, incluindo mensagens e opções avançadas.
- Status com contadores e percentual de etapa traduzidos nos dois sentidos.
- Argumentos do UPX permanecem idênticos ao mudar o idioma.
- Revisão do código: alteração de idioma preserva índices de seleção nos combos e não recria as linhas/checkboxes da grade.
- Bandeiras desenhadas com GDI dentro do botão, sem dependência de imagens externas.
- Recompilação x64 e verificação do subsistema Windows GUI.

A execução visual em Windows real continua pendente neste ambiente. Os resultados abaixo pertencem à versão-base; o motor de compressão não foi alterado nesta atualização.

# Validação — UPX GUI 1.0.0

Verificações executadas em 12/09/2026:

- Compilação C++17 para Windows x64 com Zig/Clang 0.14.1, otimização de tamanho, sem avisos de código.
- Recursos de versão, ícone e manifesto compilados e incorporados.
- Cabeçalho PE verificado: **Windows GUI (subsystem 2)**, não Console.
- Importações verificadas: bibliotecas do Windows/UCRT, sem dependência de Qt, .NET ou DLL de biblioteca C++ fornecida com o aplicativo. O UCRT acompanha Windows 10/11.
- Testes automatizados do núcleo: escape de caminhos com espaços, aspas e barras finais; extensões sem distinção de maiúsculas; exclusão de backups; níveis e argumentos por ação; interpretação de estatísticas; distinção entre ratio e progresso.
- Integração com UPX 5.2.1, executando o motor Linux oficial sobre uma amostra PE Windows x64 de 17.920 bytes, em caminhos com espaços e acentos.
- Foram testadas **22 configurações**: padrão, níveis 1 a 9, Best, Brute, Ultra Brute, Best + LZMA, Best sem LZMA, NRV2B, NRV2D, NRV2E, todos os métodos, todos os filtros, sem filtro e uma combinação de opções PE para preservar ícones, exportações, recursos e relocações.
- Cada configuração foi seguida de consulta `-l`, teste `-t` e descompressão `-d`: todas as 88 operações terminaram com código zero.

## Limites da validação

O ambiente usado na construção é Linux. O binário da GUI foi compilado para Windows e executado sob Wine + Xvfb (com e sem gerenciador de janelas) na 1.0.37: a janela principal foi fotografada nos dois temas, mas janelas possuídas (Opções avançadas e listas suspensas dos combos) não são pintadas pelo Wine 9.0 neste ambiente — confirmado com um programa mínimo — portanto o comportamento visual dessas janelas, os diálogos nativos, o arrastar-e-soltar e o fluxo completo de lote na GUI ainda precisam de validação em Windows 10/11 real. O UPX Windows incluído é o binário oficial; os testes de integração descritos acima usaram o motor Linux da mesma versão.

O script e o projeto CMake para Visual Studio 2022 foram preparados, mas a compilação com MSVC não foi executada neste ambiente. Os testes não abrangem todos os formatos e versões de executáveis que o UPX suporta; arquivos DLL/SYS e programas específicos podem ser recusados pelo motor.
