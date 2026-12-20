UPX GUI 1.0.41
Interface gráfica para UPX — Windows 10/11 x64
Caio Fonseca | Copyright © 2026. Todos os direitos reservados.

COMO EXECUTAR
Abra dist\UPX_GUI.exe (ou UPX_GUI.exe quando este Readme estiver em dist).
O pacote inclui upx.exe. Use Localizar para selecionar outro motor UPX.
Não é necessário instalar Python, Qt, .NET ou Visual Studio para executar.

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
Licenças do UPX em dist\UPX-licencas; licença picojson também incluída.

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

Interface 1.0.22: status em linha única, com reticências quando necessário;
resumos completos no log e diálogo. Botões laterais acompanham a altura
da lista. Rótulo inglês de sucesso: Processed bytes (success), com o mesmo
padrão de descrição nos demais idiomas.

ALTERAÇÕES 1.0.24
Backup condicionado ao sucesso: prepara uma cópia temporária do original antes
 de executar o UPX. Apenas código de saída zero publica o arquivo .bak.
Falha de execução descarta somente a cópia temporária desta tentativa, sem
 apagar backups anteriores. Testar/Consultar não criam backup.
Problemas ao descartar ou publicar são informados no log, com o caminho.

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

ALTERAÇÕES 1.0.26
Detalhe (output) omite o rótulo upx: e o caminho do arquivo antes da mensagem.
O log completo continua preservando a saída original do UPX.
Selecione o texto no log com o mouse e pressione Ctrl+C para copiar.
Com o foco no log, Ctrl+C tem prioridade sobre o atalho Comprimir.
A chegada de novas mensagens preserva a seleção; durante o arraste do mouse,
 a atualização visual fica pendente até soltar o botão.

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

ALTERAÇÕES 1.0.29
Com o foco no log, Ctrl+A seleciona todo o texto. Ctrl+C copia a seleção.
A seleção permanece preservada durante a chegada de novas mensagens.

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

ALTERAÇÕES 1.0.33
Imediatamente usa apenas Alt+P, I: abra Parar execução com Alt+P, solte
 as teclas e pressione I. Alt+X removido. Menu e hints atualizados.

ALTERAÇÕES 1.0.37
Menu de contexto vira botão com seta: Adicionar registra o menu UPX GUI no
 Explorer; Remover apaga o registro. A opção indisponível fica cinza. Alt+X
 abre o menu (A: Adicionar; R: Remover). Os menus Marcar, Backups… e Menu
 de contexto seguem o tema claro/escuro. Tema escuro passa para o lado de
 Adicionar diretório…. Corrigida a cor da barra de seleção dos combos em
 Opções avançadas no tema escuro.

ALTERAÇÕES 1.0.38
Layout da faixa de opções conforme o mockup: combos Nível / estratégia, Algoritmo e Filtro mais estreitos e à esquerda; linha de botões com Opções avançadas…, Realizar backup, Backups…, Menu de contexto, Perfis… e Ajuda UPX. O checkbox de backup passa a se chamar "Realizar backup". Dropdowns dos combos abrem com 310 de largura. Barra de título de Opções avançadas escura no tema escuro; botões de seta dos combos escuros no tema escuro.

ALTERAÇÕES 1.0.39
Layout da faixa de opções conforme o novo mockup: combos Nível / estratégia (188), Algoritmo (169) e Filtro (190) mais largos e à direita; botões Opções avançadas… (188), Realizar backup em x=221, Backups… (190), Menu de contexto (137) em x=611; Perfis… e Ajuda UPX ancorados à direita.

ALTERAÇÕES 1.0.40
Barra de rolagem da grid dos arquivos escura no tema escuro (a ListView mantém o tema DarkMode_Explorer). O botão passa a se chamar "Menu contexto" (antes "Menu de contexto").

ALTERAÇÕES 1.0.41
Menu do botão Perfis… desenhado conforme o tema (antes ficava claro no tema escuro). O menu Parar execução tinha o mesmo problema e foi convertido junto.