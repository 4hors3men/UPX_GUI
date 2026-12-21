# CHANGELOG — UPX GUI 1.0.41

Data: 20 de dezembro de 2026. Versão anterior: 1.0.40.

## Menu do botão Perfis… no tema escuro

- O menu do botão **Perfis…** (Salvar perfil… / Carregar perfil…) usava o menu nativo do Windows (`TrackPopupMenu` direto), e ficava claro mesmo com o tema escuro aplicado. Agora ele usa o `showThemedPopup`, como os menus de Marcar, Backups… e Menu contexto: fundo escuro e texto claro no tema escuro, cores do sistema no tema claro, item sob o mouse/teclado em azul. Os rótulos, atalhos (Alt+F, S / Alt+F, C) e o comportamento (Salvar abre o diálogo de salvar, Carregar abre o de carregar) não mudam.
- O menu **Parar execução** tinha exatamente o mesmo problema (menu nativo) e foi convertido junto: os itens cinza passam a ser itens desativados do menu temático — "Imediatamente" fica desativado quando não há lote em andamento, e "Após arquivo atual" fica desativado depois que a parada já foi solicitada.
- O menu de idioma continua nativo, porque ele mostra as bandeiras ao lado de cada idioma (bitmaps), e o `showThemedPopup` não suporta bitmaps. Não é o mesmo caso.
- Arquivo: `src/main.cpp` (casos `SAVEPROFILE` e `STOP` no `WM_COMMAND`).

## Documentação (LEIA-ME.md e Readme.txt)

- Reorganização dos dois arquivos: tradução em inglês incluída, com o inglês como primeiro idioma e o português após o separador; nova introdução explicando o objetivo da aplicação ("Interface gráfica para o UPX") e o objetivo do próprio UPX (compactar executáveis mantendo-os executáveis); removido o texto "Não é necessário instalar .NET, Qt, Python ou o Visual Studio para usar o executável."; removido o segmento "Atualização atual — leiaute, totais e temas".
- Histórico de versões unificado no final de cada idioma, em ordem decrescente (1.0.41 → 1.0.9 no LEIA-ME.md; 1.0.41 → 1.0.22 no Readme.txt), juntando as partes que estavam separadas; os atalhos do menu Marcar passam a ficar junto com os demais atalhos.
- Na versão para download, o executável fica na raiz da pasta extraída (`UPX_GUI.exe`, sem `dist\`); as licenças ficam na pasta `UPX-licencas` e em `PICOJSON-LICENSE.txt`, ao lado do executável. A referência a `dist\UPX_GUI.exe` permanece apenas na seção de compilação, que é a saída do build a partir do código-fonte.
- Arquivos: `LEIA-ME.md`, `Readme.txt`. Sem alteração de código; versão continua 1.0.41.
- `README.md` criado com o mesmo conteúdo do `LEIA-ME.md` reorganizado: o GitHub só exibe como readme padrão o arquivo chamado `README.md`; o `LEIA-ME.md` continua no projeto.

## Versão

- 1.0.41 em `src/main.cpp` (título e Sobre), `src/i18n.hpp`, `src/translations.hpp`, `src/app.rc`, `src/app.manifest`, `CMakeLists.txt`, `LEIA-ME.md`, `Readme.txt` e `VERSIONAMENTO.md`.

## Testes incluídos

- `tests/ui_controls_windows_tests.cpp`: o bloco de menus temáticos passa a medir os itens do Perfis (Salvar/Carregar perfil…) e o item desativado do Parar execução, e desenha o item desativado no tema escuro (fundo da superfície).

## O que testar no Windows

1. No tema escuro, abrir o menu do botão Perfis…: fundo escuro, texto claro, item sob o mouse em azul. No tema claro, continua como antes.
2. No tema escuro, com um lote em andamento, abrir o menu Parar execução (Alt+P): fundo escuro, e os itens indisponíveis em cinza.


# CHANGELOG — UPX GUI 1.0.40

Data: 16 de dezembro de 2026. Versão anterior: 1.0.39.

## Barra de rolagem da grid dos arquivos no tema escuro

- A grid dos arquivos (ListView) mantinha o tema limpo no tema escuro, e a barra de rolagem ficava clara, no estilo clássico. Agora a ListView mantém o tema `DarkMode_Explorer` no tema escuro, como os demais controles, e a barra de rolagem passa a ser escura.
- As cores das linhas continuam vindo do desenho customizado (NM_CUSTOMDRAW: texto claro, fundo da superfície, item selecionado azul), o cabeçalho continua desenhado pelo `headerProc` e o fundo/texto da grade continuam definidos por `ListView_SetBkColor`/`ListView_SetTextColor`.
- Arquivo: `src/theme.hpp` (`theme::child`: removida a limpeza do tema da ListView no tema escuro).

## Botão "Menu contexto"

- O botão passa a se chamar **"Menu contexto"** (antes "Menu de contexto"). A largura (137) não muda, pois o texto novo é mais curto e continua cabendo. A dica do botão passa a mostrar "Menu contexto (Alt+X)" e a lista de atalhos do Readme.txt foi atualizada.
- As traduções nos outros idiomas não mudam (já são os equivalentes naturais: "Context menu", "Menú contextual", "Menu contestuale", "Kontextmenü", "Menu contextuel", "Контекстное меню", "右键菜单", "संदर्भ मेनू"). A chave de configuração interna (`MenuContexto`) e o nome do menu no Explorer ("UPX GUI") não mudam.
- Arquivos: `src/main.cpp` (rótulo do botão e tabela de atalhos), `src/i18n.hpp` (catálogo de contexto), `Readme.txt` (lista de atalhos).

## Versão

- 1.0.40 em `src/main.cpp` (título e Sobre), `src/i18n.hpp`, `src/translations.hpp`, `src/app.rc`, `src/app.manifest`, `CMakeLists.txt`, `LEIA-ME.md`, `Readme.txt` e `VERSIONAMENTO.md`.

## Testes incluídos

- `tests/ui_controls_windows_tests.cpp`: novo texto do botão ("Menu contexto") e cores da grid no tema escuro (fundo da superfície e texto claro após aplicar o tema escuro).

## O que testar no Windows

1. No tema escuro, com arquivos na grid, a barra de rolagem (vertical e horizontal) da grid dos arquivos deve ser escura, e as linhas/cabeçalho devem continuar como antes (fundo escuro, texto claro, item selecionado azul).
2. O botão deve se chamar "Menu contexto" e a dica dele mostrar "Menu contexto (Alt+X)".


# CHANGELOG — UPX GUI 1.0.39

Data: 16 de dezembro de 2026. Versão anterior: 1.0.38.

## Layout da faixa de opções conforme o novo mockup

- Felipe enviou um novo mockup, feito a partir do print da 1.0.38. As posições e larguras passam a ser as do novo mockup, medidas no arquivo enviado:
  - Combos: Nível / estratégia em x=16 com 188 de largura, Algoritmo em x=221 com 169, Filtro em x=406 com 190 (antes, 172 / 165 / 178 em x=16 / 206 / 390). Os rótulos acompanham os combos.
  - Botões: Opções avançadas… em x=16 com 188, Realizar backup em x=221, Backups… em x=406 com 190, Menu de contexto em x=611 com 137 (antes, 172 / 178 / 149 em x=16 / 390 / 589). Perfis… e Ajuda UPX continuam ancorados à direita.
- Arquivos: `src/main.cpp` (`createUi()` e os movimentos explícitos de `layout()`).

## Versão

- 1.0.39 em `src/main.cpp` (título e Sobre), `src/i18n.hpp`, `src/translations.hpp`, `src/app.rc`, `src/app.manifest`, `CMakeLists.txt`, `LEIA-ME.md`, `Readme.txt` e `VERSIONAMENTO.md`.

## Testes incluídos

- `tests/ui_controls_windows_tests.cpp`: geometria atualizada para o novo mockup (posições e larguras de Nível/Algoritmo/Filtro, Opções avançadas…, Realizar backup, Backups… e Menu de contexto, em `createUi` e em `layout()`); o ponto amostrado do botão de seta do combo foi ajustado para o combo mais largo (x=178).

## O que testar no Windows

1. A faixa de opções deve estar exatamente como no novo mockup: combos e botões mais largos e mais à direita, Menu de contexto mais estreito (137).
2. Os rótulos Nível / estratégia, Algoritmo e Filtro alinhados com seus combos; o checkbox Realizar backup alinhado sob o combo Algoritmo.


# CHANGELOG — UPX GUI 1.0.38

Data: 16 de dezembro de 2026. Versão anterior: 1.0.37.

## 1. Layout da faixa de opções conforme o mockup

- Os combos **Nível / estratégia**, **Algoritmo** e **Filtro** ficam mais estreitos e mais à esquerda: Nível em x=16 com 172 de largura, Algoritmo em x=206 com 165, Filtro em x=390 com 178 (antes, os três com 224 de largura em x=16, 256 e 496). Os rótulos acompanham os combos.
- A linha de botões passa a ser: **Opções avançadas…** em x=16 com 172, **Realizar backup** em x=206, **Backups…** em x=390 com 178, **Menu de contexto** em x=589 com 149, **Perfis…** e **Ajuda UPX** ancorados à direita como antes.
- O checkbox de backup passa a se chamar **"Realizar backup"** (antes "Criar backup antes de alterar"), com a tradução atualizada nos nove idiomas.
- Os dropdowns dos combos abrem com 310 de largura (o mesmo valor que `applyLanguage()` já usava), para os itens longos — por exemplo "Ultra Brute (--ultra-brute)" e "ID personalizado (avançado)" — não serem cortados pelos combos mais estreitos.
- Arquivos: `src/main.cpp`, `src/i18n.hpp`, `src/locales.tsv`, `src/translations.hpp`.

## 2. Barra de título da janela Opções avançadas no tema escuro

- Causa: a cor escura da barra de título era aplicada só depois da janela já exibida (`theme::apply()` em `showAdvanced()`), e o Windows mantinha a barra branca. A janela principal não tinha o problema porque aplica a cor durante a criação (WM_CREATE), antes de ser exibida.
- Correção: `theme::titleBar()` passa a ser chamado no WM_CREATE da janela Opções avançadas (antes da primeira exibição) e reaplicado ao ativar/exibir a janela; quando a janela já está visível, a correção força o recálculo do frame (`SetWindowPos` com `SWP_FRAMECHANGED`) para o DWM repintar a barra.
- Arquivos: `src/main.cpp`, `src/theme.hpp`.

## 3. Botões de seta dos combos no tema escuro

- Causa: o tema `DarkMode_Explorer` não escurece o botão de seta dos combos owner-drawn (CBS_OWNERDRAWFIXED), então ele continuava branco no tema escuro — na janela principal e em Opções avançadas — mesmo com o campo do combo e os itens do dropdown escuros.
- Correção: novo `theme::comboProc` (subclass dos combos): no tema escuro, após a pintura padrão, o botão de seta é pintado com a cor do tema (normal, hover, aberto/pressionado e desabilitado) e a seta clara é desenhada por cima. No tema claro, o comportamento nativo é preservado.
- Arquivos: `src/theme.hpp`.

## Versão

- 1.0.38 em `src/main.cpp` (título e Sobre), `src/i18n.hpp`, `src/translations.hpp`, `src/app.rc`, `src/app.manifest`, `CMakeLists.txt`, `LEIA-ME.md`, `Readme.txt` e `VERSIONAMENTO.md`.

## Testes incluídos

- `tests/ui_controls_windows_tests.cpp` (estendido): geometria do mockup (posições e larguras de Nível/Algoritmo/Filtro, Opções avançadas…, Realizar backup, Backups… e Menu de contexto, em `createUi` e em `layout()`), texto "Realizar backup" no checkbox e botão de seta do combo escuro no tema escuro (via WM_PRINTCLIENT).

## O que testar no Windows

1. A faixa de opções deve estar exatamente como no mockup: combos mais estreitos e à esquerda, botões na nova posição, checkbox "Realizar backup".
2. Abrir os dropdowns de Nível, Algoritmo e Filtro: os itens longos aparecem inteiros (dropdown mais largo que o combo fechado).
3. Opções avançadas no tema escuro: a barra de título da janela fica escura (não branca) e os botões de seta dos combos ficam escuros; o dropdown continua com os itens escuros e o selecionado em azul.
4. Janela principal no tema escuro: os botões de seta dos combos (Nível, Algoritmo, Filtro) também ficam escuros.

# CHANGELOG — UPX GUI 1.0.37

Data: 15 de dezembro de 2026. Versão anterior: 1.0.33 na documentação / 1.0.36 no executável; versão alinhada em 1.0.37 em código, recursos, CMake e documentação.

## 1. Menu de contexto vira botão com duas opções

- O checkbox "Menu de contexto" foi substituído por um botão "Menu de contexto" com seta (BS_SPLITBUTTON), no mesmo lugar da linha das opções, usando os botões Marcar e Backups como referência.
- O botão abre um menu com duas opções: **Adicionar** e **Remover**. Adicionar registra o menu "UPX GUI" no Explorer (clique com o botão direito em .exe, .dll, .sys, .ocx, .cpl, .scr, .com, .acm e .ax, com "Adicionar à lista", "Comprimir" e "Descomprimir"); Remover apaga o registro.
- A opção indisponível fica cinza conforme o estado real do registro (novo `shellctx::isInstalled()`), e não conforme um checkbox: se o menu já está registrado, Adicionar fica cinza; se não está, Remover fica cinza.
- Atalho **Alt+X** abre o menu (A: Adicionar; R: Remover). O Alt+X estava livre desde a 1.0.33, quando deixou de ser o acesso direto à parada imediata. A dica do botão mostra "Menu de contexto (Alt+X)".
- A preferência salva (`MenuContexto` em config.ini) passa a refletir o estado real do registro; ao trocar o idioma, os verbos do registro são regravados traduzidos, como antes.
- Arquivos: `src/main.cpp`, `src/shell_context.hpp`, `src/shell_context.cpp`, `src/i18n.hpp`, `src/locales.tsv`, `src/translations.hpp`.

## 2. Menus Marcar, Backups e Menu de contexto conforme o tema

- Os três menus passam a ser desenhados pelo aplicativo (owner-drawn, `showThemedPopup`): no tema escuro, fundo escuro e texto claro; no tema claro, cores do sistema. O item sob o mouse/teclado fica com a barra azul; o item indisponível fica cinza.
- Os menus Parar execução e Perfis… continuam com o desenho nativo do Windows, como antes.
- Arquivos: `src/main.cpp`.

## 3. Checkbox Tema escuro ao lado de Adicionar diretório

- O checkbox "Tema escuro" saiu da linha das opções e passou para o lado direito do botão "Adicionar diretório…". O botão "Menu de contexto" ocupa o lugar que era dele na linha das opções.
- Atalho (Ctrl+T) e comportamento inalterados.
- Arquivos: `src/main.cpp`.

## 4. Cor da barra de seleção em Opções avançadas (tema escuro)

- Causa: a parte fechada de um combo é desenhada com o estado "selecionado" sempre que o combo tem o foco, então o primeiro combo da janela (Ícones, que recebe o foco ao abrir) aparecia como uma barra azul cheia de ponta a ponta no tema escuro.
- Correção (`src/theme.hpp`): a barra azul agora aparece somente no item selecionado dentro do dropdown aberto; a parte fechada do combo mantém a superfície do tema e indica o foco com o retângulo de foco. O mesmo desenho é usado pelos combos da janela principal.
- Arquivos: `src/theme.hpp`.

## Versão

- 1.0.37 em `src/main.cpp` (título e Sobre), `src/i18n.hpp`, `src/translations.hpp`, `src/app.rc`, `src/app.manifest`, `CMakeLists.txt`, `LEIA-ME.md`, `Readme.txt` e `VERSIONAMENTO.md`.

## Testes incluídos

- `tests/ui_controls_windows_tests.cpp` (estendido): Menu de contexto como split button, Tema escuro ao lado de Adicionar diretório, e medir/desenhar item de menu temático nos dois temas.
- `tests/combo_draw_test.cpp` (novo): cores exatas dos itens de combo — item selecionado azul, item comum na superfície escura, parte fechada com foco sem barra azul.
- `tests/advanced_visual_test.cpp` (novo): abre Opções avançadas no tema escuro com o primeiro combo aberto, para fotografia de tela.

## O que testar no Windows

1. Botão "Menu de contexto": Adicionar registra o menu no Explorer (botão direito num .exe mostra "UPX GUI" com as três ações) e Remover apaga; a opção indisponível fica cinza; Alt+X abre o menu.
2. Menus Marcar, Backups… e Menu de contexto nos dois temas (fundo, texto e barra azul do item).
3. "Tema escuro" ao lado de "Adicionar diretório…" e "Menu de contexto" na linha das opções.
4. Opções avançadas no tema escuro: abrir um combo — o item selecionado no dropdown fica com a barra azul e os demais escuros; com o combo fechado e com foco, ele fica escuro (sem barra azul cheia).
