# UPX GUI 1.0.41

Interface gráfica nativa em C++ para Windows 10/11 x64. A pasta `dist` contém a aplicação e o UPX oficial 5.2.1. Não é necessário instalar .NET, Qt, Python ou o Visual Studio para usar o executável.

## Versão 1.0.24

- Backup original preparado em arquivo temporário; publicado como .bak apenas após sucesso do UPX. Falhas descartam a cópia desta tentativa e preservam backups anteriores.
- Menu Marcar com letras de acesso únicas e combinações indicadas ao lado de cada opção: Alt+M, seguido de L/D/T/E/I/N/C/S/O/U/F/A.
- Letras estáveis nos nove idiomas; iniciais priorizadas quando não há colisão.
- Próxima revisão: 1.0.25.

## Histórico — versão 1.0.23

- Colunas fixas Diferença (%) e Diferença (bytes), traduzidas nos nove idiomas.
- Diferença em bytes = Depois - Antes; percentual = (Depois - Antes) / Antes x 100. Compressão apresenta redução negativa e descompressão expansão positiva.
- Cada linha usa seus tamanhos próprios; trocar a ação no combo não modifica valores nem sinais. CSV e ordenação seguem o mesmo cálculo.
- Próxima revisão: 1.0.24.

## Histórico — versão 1.0.22

- Novos atalhos: Alt+I importar, Alt+R remover itens marcados, Alt+M menu Marcar, Alt+K menu Backups e Alt+G limpar log.
- Ctrl+B alterna backup; Ctrl+C/D/T/L selecionam Comprimir/Descomprimir/Testar/Consultar. Não iniciam o lote.
- Dicas traduzidas para todos os controles com atalhos, incluindo os atalhos anteriores, no formato Comando (combinação). Combo Ação mostra os quatro atalhos.
- Atalhos respeitam controles desabilitados, diálogos modais e prevenção de repetição da tecla. Na janela principal, Ctrl+C tem a função solicitada de selecionar Comprimir; copiar texto continua disponível no menu de contexto.
- Próxima revisão: 1.0.23.

## Histórico — versão 1.0.21

- Padronização do totalizador: Processed bytes (success) em inglês e estrutura equivalente nos demais idiomas.
- Status em linha única, impedindo sobreposição após exclusão de backups; log e diálogo mantêm mensagem completa.
- Botões laterais alinhados à base da lista, inclusive ao ajustar a altura; separador e extensões deslocados para baixo conforme mockup.
- Próxima revisão: 1.0.22.

## Histórico — versão 1.0.20

- Layout conforme mockup: Backups abaixo de Filtro, Ajuda UPX à direita, alinhamento dos botões de origem com Restaurar padrões.
- Perfis… reúne Salvar perfil… e Carregar perfil…; removido o botão separado de carregar.
- Limpar log com ícone vetorial de lixeira, sem legenda visível, com dica traduzida ao passar o mouse.
- Texto Restaurar backups no plural.
- Totalizadores reorganizados com razão de sucesso, bytes resultantes e percentuais solicitados. Ratio total considera tamanhos finais disponíveis e tamanhos de entrada dos itens sem resultado final.
- Próxima revisão: 1.0.21.

## Histórico — versão 1.0.19

- Base: projeto enviado pelo usuário; preservados ajustes de inclusão GDI+ e layout.
- Menu Backups…: restauração e exclusão restritas aos itens marcados, com confirmação, log por arquivo e resumo sucesso/falha. Desabilitado sem marcações ou durante processamento.
- Restauração: maior sufixo numérico; cópia completa preparada antes de excluir o destino, seguida da reposição. Backup original mantido. Exclusão remove somente .bak e .N.bak correspondentes.
- Novos totalizadores: arquivos tentados/sucesso/falha, bytes total e percentuais de bytes processados e redução. Denominador: bytes do lote inteiro; numerador processado: sucessos. Não iniciados não contam como falhas.
- Conversão Unicode sem codecvt obsoleto, cópia limitada no nome de exportação e log completo da compilação.
- Próxima revisão: 1.0.20.

## Histórico — versão 1.0.18

- Controles reposicionados conforme o mockup: opções avançadas, backup, ajuda e tema abaixo dos combos; configurações e perfis à direita.
- Checkbox renomeado para Tema escuro.
- Separador dos totalizadores alterado para 148 hífens.
- Próxima revisão: 1.0.19.

## Histórico — versão 1.0.17

- No tema escuro, checkbox marcado não colore a linha de azul; somente as linhas selecionadas (realçadas) recebem esse fundo, como no tema claro.
- Marcar > Linhas selecionadas (Desmarcar) desmarca somente as linhas realçadas e preserva as demais marcações. Linhas selecionadas permanece como primeira opção.
- Novo globo enviado em WebP incorporado como PNG, com os mesmos pixels e transparência, para leitura pelo GDI+ do Windows.
- Próxima revisão: 1.0.18.

## Histórico — versão 1.0.16

- Corrigida a geometria dos combos: a largura fechada não usa mais a largura expandida da lista. A lista aberta continua permitindo textos longos.
- Importar… ao lado de Exportar…; Ajuda UPX foi para a linha superior para preservar os tamanhos dos comandos.
- Lotes com exatamente um arquivo marcado mostram somente a barra geral. O espaço liberado amplia a grid; em lotes com vários arquivos voltam as duas barras. A decisão usa os arquivos efetivamente incluídos no lote, não a quantidade total da grid.
- Imagem de globo fornecida incorporada diretamente no executável. Renderização proporcional por GDI+ do Windows, sem arquivo de imagem externo em dist.
- Backup: arquivo.ext.bak. Havendo colisão, arquivo.ext.1.bak, arquivo.ext.2.bak etc., sem sobrescrever backups existentes.
- Próxima revisão: 1.0.17.

## Histórico — versão 1.0.15

- **Importar CSV…** (linha superior) carrega os caminhos dos relatórios exportados pelo UPX GUI, em qualquer um dos nove idiomas. Substitui a grid pelos arquivos válidos, sem expandir pastas nem aplicar filtro de extensão. Duplicados, ausentes, diretórios/links e executáveis da própria aplicação/motor em uso são ignorados e contabilizados. CSV inválido ou sem arquivos válidos mantém a grid anterior.
- Os tamanhos e formatos são consultados no disco. Status reconhecidos do relatório são preservados para marcar por resultado; percentuais e tamanhos finais antigos não são reutilizados. Todos os itens importados começam marcados. Uma nova listagem volta a usar as origens da aplicação.
- Menu Marcar: Linhas selecionadas permanece em primeiro; inclui Comprimido, Descomprimido, Teste OK, Consultado, Na fila e Não iniciado. Em inglês, o botão passa a **Mark**.
- Linhas marcadas ou selecionadas mantêm fundo azul e texto branco no modo escuro, inclusive durante processamento e sem foco.
- Botão único de idioma (globo), à direita de Sobre, com nomes nativos, bandeiras e idioma atual marcado. Idiomas: Português-BR, English, Español, Italiano, Deutsch, Français, Русский, 简体中文 e हिन्दी.
- Idioma persistido nas configurações e perfis JSON. Perfis anteriores PT/EN continuam compatíveis. Os atalhos mantêm as mesmas letras em todos os idiomas.
- Traduções da interface incorporadas; saída bruta/ajuda do executável UPX e mensagens técnicas de bibliotecas continuam no idioma de origem. Botões nativos de diálogos do Windows dependem dos idiomas instalados no sistema.
- Próxima revisão: 1.0.16.

## Histórico — versão 1.0.14

- Marcar > Linhas selecionadas marca as linhas realçadas, preservando as outras marcações (Ctrl/clique e Shift/clique selecionam várias linhas).
- Readme.txt incluído na raiz e junto ao executável, com instruções e atalhos.
- Apenas na descompressão, progresso temporal estimado pelo tamanho de entrada e calibrado pela duração dos sucessos do lote. Primeiro arquivo usa hipótese inicial de 16 MiB/s e 0,2 s de inicialização. O avanço é explicitamente estimado, limitado a 99% antes da conclusão; não é um percentual informado pelo UPX.
- A barra total continua ponderada pelos tamanhos de entrada, incluindo a fração estimada do arquivo atual. Compressão continua usando a saída do UPX.
- Próxima revisão: 1.0.15.

## Histórico — versão 1.0.13

- Atalhos fixos em Português e Inglês: Alt+C (Limpar lista), Alt+L (Listar arquivos), Alt+S (Iniciar), Alt+P (Parar após atual), Alt+E (Exportar).
- Atalhos respeitam os botões desabilitados e o bloqueio por janelas internas. Manter a tecla pressionada não repete o comando.
- Corrigido o contraste dos controles de seleção após trocar o idioma no modo escuro: repintura completa após alterar o texto e reaplicação do tema ao finalizar a tradução.
- Próxima revisão: 1.0.14.

## Histórico — versão 1.0.12

- Listar arquivos exibe uma janela centralizada com animação e bloqueia a interação com a janela principal até finalizar. A busca permanece em segundo plano; o bloqueio também é liberado em caso de erro.
- Contorno de foco dos checkboxes no tema escuro limitado ao texto, com alinhamento vertical corrigido.
- Texto atualizado para Etapa UPX (Geral).
- Próxima revisão: 1.0.13.

## Histórico — versão 1.0.11

- Carregar perfil preserva a lista atual, as marcações e a disponibilidade de Iniciar. Extensões e subdiretórios do perfil são usados na próxima listagem solicitada pelo usuário. Uma lista já pendente antes do carregamento continua pendente.
- Próxima revisão: 1.0.12.

## Histórico — versão 1.0.10

- Corrigido o botão Marcar: tamanho de 86 × 29 e posição entre Parar após atual e Remover, sem sobreposição. Um argumento indevido na criação do controle deslocava suas coordenadas e dimensões.
- Próxima revisão: 1.0.11.

## Histórico — versão 1.0.9

- **Remover** retira os itens marcados da grid; não exclui arquivos do disco nem altera as origens. Os itens podem reaparecer ao listar as origens novamente.
- Restaurar padrões mantém a lista e o estado de disponibilidade de Iniciar. As opções padrão de extensões/subdiretórios se aplicam à próxima listagem.
- Coluna Compressão/Descompressão dimensionada pelo texto mais longo, no idioma atual.
- Output em Consolas; totalizadores alinhados com pontos e separador de 160 hífens.
- Descompressão: barra numérica preenchida pela proporção do tamanho observado no arquivo temporário em relação ao tamanho original consultado com UPX -l. A consulta e a observação são somente leitura. O UPX continua responsável por todas as alterações nos arquivos.
- Enquanto o UPX trabalha em memória e ainda não grava dados, o percentual pode ficar parado. Arquivos pequenos podem ir diretamente de 0% para 100%. Caso o tamanho original ou o temporário não esteja acessível, permanece em 0% até concluir; não inventa percentuais por tempo. A medida é da saída gravada, não do trabalho interno do descompressor.
- Progresso limitado a 99% antes de o processo encerrar; ao encerrar a tentativa, 100% com sucesso/falha no status. O total pondera cada fração pelo tamanho do arquivo de entrada; com um único arquivo, as barras coincidem.
- Versão **1.0.9**; próxima revisão **1.0.10**.

## Atualização atual — leiaute, totais e temas

- Nova coluna **Redução (bytes)** imediatamente após **Depois (bytes)**: `Antes − Depois`, com ordenação numérica e inclusão no CSV. Na descompressão, o valor fica negativo quando o tamanho aumenta.
- Ao final do log, após `--------`, aparecem **Bytes não processados**, **Bytes processados (sucesso)** e **Bytes reduzidos**. Os totais consideram apenas os arquivos marcados para o lote atual, incluindo uma eventual interrupção.
- **Modo escuro** na linha de Adicionar arquivos/diretório alterna entre os temas claro e escuro. Aplica-se à janela principal, controles, grade, Opções Avançadas e mensagens da aplicação. As barras permanecem azuis. Diálogos de seleção de arquivos/pastas e detalhes do desenho nativo do Windows podem seguir o tema do sistema.
- O tema é salvo com **Manter configurações** e incluído nos perfis JSON. Perfis antigos sem esse campo continuam aceitos e usam o modo claro.
- **ESC não fecha a janela principal**. Fecha as janelas internas ou recolhe o combo aberto.
- Campos **UPX** e **Extensões** somente leitura, permitindo selecionar/copiar seu texto. O caminho do UPX é alterado por **Localizar…**. As extensões podem ser recuperadas de perfis JSON.
- Borda direita do campo UPX alinhada com a lista de origens; Localizar alinhado com os botões à direita da lista.
- Leiaute conforme o mockup: perfis, Manter configurações e Restaurar padrões na linha abaixo dos combos; Opções Avançadas à direita dos combos e backup logo abaixo. A área de origens continua redimensionável.

### Definição dos totalizadores

- **Bytes não processados:** soma de Antes dos arquivos do lote que falharam ou não chegaram a iniciar.
- **Bytes processados (sucesso):** soma de Antes dos arquivos concluídos com sucesso.
- **Bytes reduzidos:** soma de Antes − Depois dos arquivos concluídos com sucesso. Pode ser negativa na descompressão.

Exemplo: sucesso de 100 para 40 bytes, falha de 300 bytes e arquivo de 50 bytes não iniciado resultam em 350 bytes não processados, 100 bytes processados com sucesso e 60 bytes reduzidos. Os dados permanecem no log e na exportação TXT; a coluna de redução integra o CSV.

## Idiomas

À direita de Sobre, o botão de globo abre um menu com as nove opções e suas bandeiras. O idioma atual aparece marcado. A troca não exige reiniciar e preserva origens, marcações, resultados e opções.

A chave Idioma do config.ini e os perfis JSON usam pt-BR, en-GB, es-ES, it-IT, de-DE, fr-FR, ru-RU, zh-CN ou hi-IN. Bandeiras e traduções estão incorporadas no executável.

A tradução cobre rótulos, botões, combos, opções avançadas, Sobre, mensagens da aplicação, status existentes na grade e cabeçalhos CSV. O log já registrado e a saída bruta do UPX mantêm seu idioma original. Controles fornecidos pelo Windows nos seletores de arquivos/pastas e mensagens do sistema também dependem dos idiomas instalados no Windows.

Durante busca/processamento, o botão de idioma fica temporariamente desabilitado, assim como as outras configurações. É liberado ao concluir ou parar o lote.

## Como usar

1. Extraia todo o ZIP e abra `dist\UPX_GUI.exe`.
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
- `src/vendor/picojson.h`: biblioteca JSON incorporada, licença em `dist/PICOJSON-LICENSE.txt`.
- `tests/update_tests.cpp`: testes de perfis, configurações de sessão, terminal, percentuais e pesos proporcionais do lote.
- `VALIDACAO.md`: verificações realizadas e limites.
- `third_party/upx-5.2.1-src.tar.xz`: código-fonte correspondente ao UPX distribuído, com suas próprias licenças.

Para executar os testes de núcleo em Linux: `g++ -std=c++17 tests/core_tests.cpp -o core_tests && ./core_tests`. Em um prompt de desenvolvedor Windows: `cl /std:c++17 /EHsc /utf-8 tests\core_tests.cpp /Fe:core_tests.exe` e `core_tests.exe`.

## UPX e licenças

UPX é um projeto independente. Os arquivos de licença do UPX estão em `dist/UPX-licencas`. O código correspondente ao motor está em `third_party`. Para redistribuir o motor, mantenha a documentação e cumpra sua licença.

Fontes oficiais: [UPX](https://upx.github.io/), [release 5.2.1](https://github.com/upx/upx/releases/tag/v5.2.1), [código do UPX](https://github.com/upx/upx/tree/v5.2.1).

## 1.0.25

Backups: Alt+B; menu R (restaurar), A (apagar mais recente), T (apagar todos). Nova coluna Detalhe (output), exportação/importação CSV e hints para células truncadas de nome, caminho e detalhe.

## 1.0.26

Detalhe sem prefixo UPX/caminho. Seleção do log preservada durante atualizações; Ctrl+C copia quando o log está em foco.

## 1.0.27

Contagem de backups na confirmação de exclusão de TODOS; atalhos Alt+O/T/F/A/D e F1; coluna Detalhes (output), com output igual nos nove idiomas; ícone na janela Sobre e compilação otimizada para tamanho com LTO/IPO.

## 1.0.28

Contagem de arquivos com backups dentre os marcados; novos backups .UPX.bak com suporte aos antigos; Perfis com Alt+F, S/C; Tema escuro Ctrl+T e Testar Ctrl+Shift+T.

## 1.0.29

Ctrl+A seleciona todo o texto quando o foco está no log; Ctrl+C copia a seleção.

## 1.0.30

Correção do salto inicial para 50% em etapas UPX omitidas; proteção contra quadros parciais do terminal e exclusão da preparação do processo da estimativa de descompressão. Total por tamanho preservado.

## 1.0.31

Interromper agora (Alt+X), com confirmação, encerra o UPX atual e cancela o restante do lote. Em operações que alteram arquivos, usa cópia temporária para recuperação mesmo com backup desmarcado. Falhas de restauração preservam a cópia e reportam o caminho. Parar após atual (Alt+P) preservado.

## 1.0.32

Menu Parar execução (Alt+P, I/A), setas nos botões com menu, barra única para um arquivo marcado e correção da seleção por hover na grid. Alt+X preservado para interrupção imediata.

## 1.0.33

Imediatamente: apenas Alt+P, I. Acesso direto por Alt+X removido.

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
