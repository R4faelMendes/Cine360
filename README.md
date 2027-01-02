# Cine360 0.42 para Xbox 360 RGH

Filmes e séries online em português. O Xbox consulta as fontes automaticamente, sem depender de um PC durante a reprodução.

## Instalação

1. Extraia a pasta Cine360-042 no HD ou pendrive. Mantenha a versão anterior em outra pasta.
2. Confira data, hora e conexão do Xbox. Se a TV aceitar, configure 1080p a 60 Hz no console.
3. Abra default.xex pelo Aurora. Use A para ver os detalhes e A de novo para assistir.

## Logo e capa do Aurora

O cabeçalho já inclui a nova marca. Para atualizar a sua instalação, guarde uma cópia do executável antigo e substitua apenas o arquivo default.xex. Mantenha os arquivos .bin na pasta do Cine360.

A [pasta de arte](arte/) inclui a capa, o ícone e o banner para o Aurora. Siga as [instruções de instalação](arte/Instalar-Aurora.txt) para copiar os dois arquivos .asset para a entrada correta da biblioteca.

![Arte do Cine360](arte/PNG/Capa.png)

## RedeCanais HD

No catálogo, aperte **Y** e depois **clique no analógico direito (RS)**. Abra uma ficha com **A**. Em séries, escolha o episódio com esquerda e direita. Aperte **A** para procurar uma opção dublada no RedeCanais HD. **B** volta uma tela.

A seção começa com **Vingadores — Doutor Destino**, **A Odisseia** e **Rauls**. A cópia de Vingadores estava marcada como HDCAM no teste. A gravação de cinema pode ter imagem e som ruins.

- **START** consulta a próxima página de filmes. **Y** faz o mesmo com as séries. A consulta roda em segundo plano. Os resultados entram no fim da lista sem mover o foco.
- O Cine360 associa fichas já presentes no catálogo pelo tipo, título e ano ou cartaz. A lista indica possíveis correspondências. Só ao abrir o vídeo o app confere se a página oferece Vidmoly com o rótulo Dublado. Alguns títulos e episódios podem ficar indisponíveis.
- As associações extras duram até fechar o aplicativo. Histórico e Minha lista usam os mesmos identificadores do catálogo principal. A seção não duplica fichas nem aumenta o total anunciado.

## Novidades e lista pessoal

- Pressione **Y duas vezes** no catálogo para ver as 33 fichas adicionadas na versão 0.40. Cada série ocupa uma ficha.
- Use o analógico esquerdo ou o direcional. **X na ficha** salva ou remove o título. No catálogo, pressione o analógico esquerdo (LS) para fazer o mesmo sem abrir a ficha. Um marcador verde identifica os títulos salvos.
- **Pressione o analógico direito (RS)** para abrir ou fechar Minha lista. A aba também está disponível com LB e RB. A lista continua salva depois de assistir.
- O arquivo Cine360-later.bin guarda até 2.048 identificadores no HD deste Xbox. Sem acesso ao HD, o app usa o cache do console. Limpar o cache pode apagar essa cópia. Sem gravação, a lista vale só nesta sessão. O formato do histórico anterior continua igual.

## Catálogo em português

A versão 0.42 abre com **7.160 filmes e documentários e 2.415 séries** com indicação de áudio em português. Cada série conta uma vez. A disponibilidade pode mudar e varia por episódio. O total é de fichas com indicação de idioma. Um link pode expirar, ficar indisponível ou conter áudio incorreto.

A página inicial prioriza os títulos em que o MegaFlix indicou uma opção BR do Upbolt. O catálogo inclui as fichas identificadas como dubladas ou nacionais pelo PobreFlix. A busca aceita nomes alternativos quando os registros foram associados. As categorias dependem do MegaFlix. START verifica lançamentos e permite novas consultas.

## Documentários BR

No catálogo, aperte **Y** e depois **X** para acessar 100 fichas de produções brasileiras. A busca também encontra esses títulos. A ficha dá crédito à emissora. O Xbox acessa o vídeo completo diretamente no servidor de origem. O pacote inclui apenas os dados do catálogo e o player.

- **TV Câmara, Câmara dos Deputados**. São 98 entradas da [TV Câmara](https://www.camara.leg.br/tv/programas), incluindo três séries com 25 episódios e o [acervo de documentários](https://www.camara.leg.br/tv/todas-edicoes?id=136). Respeite os [termos da emissora](https://www.camara.leg.br/tv/termos-de-uso/), incluindo o uso não comercial, a atribuição e a integridade das obras.
- **TV Assembleia, Assembleia Legislativa de Minas Gerais**. [Memórias Rompidas](https://www.almg.gov.br/comunicacao/tv-assembleia/videos/video/?id=1299385) e [5 NOV 15](https://www.almg.gov.br/comunicacao/tv-assembleia/videos/video/?id=2472016).

Os programas foram selecionados pela origem brasileira e pelas fichas em português. O idioma nem sempre consta da faixa de áudio. A seleção não comprova a fala de todos os participantes.

## Como o app escolhe o vídeo

Nos outros títulos, o app segue esta ordem.

1. O player tenta o Upbolt somente no campo BR. Ele ignora o campo de áudio original e os links sem indicação de idioma.
2. Se o vídeo ainda não começou, o app tenta o MixDrop na lista de fontes dubladas do PobreFlix. Para séries, ele confere os números da temporada e do episódio e ignora a lista de versões legendadas.
3. O app consulta o NetMirror em títulos associados se as primeiras opções falharem. Para iniciar, o site precisaria fornecer um arquivo compatível em seu domínio e indicar explicitamente o áudio em português. As respostas testadas não atenderam a esses requisitos. As fichas exclusivas desse site ficam fora da lista visível.
4. Se as opções anteriores falharem antes do primeiro quadro, o app tenta o RedeCanais HD nos títulos associados. Dentro da seção RedeCanais HD ele testa diretamente a opção dublada desse site. A URL temporária é obtida na hora da reprodução.

O Cine360 também verifica os idiomas que consegue ler em MP4 e HLS. Uma faixa única sem código de idioma pode usar a indicação de dublagem da fonte. O app não reconhece a voz pela fala. Uma indicação incorreta do provedor pode passar pelo filtro. Pressione B para parar ou cancelar entre tentativas. Depois do primeiro quadro, o player não reinicia o filme em outro servidor.

## Histórico neste Xbox

Pressione BACK no catálogo para ver os títulos reproduzidos, do mais recente para o mais antigo. A barra no cartaz mostra o progresso. Uma série ocupa um cartaz e guarda a posição de cada episódio. A ficha tenta selecionar a última temporada e o último episódio vistos. Pressione A para retomar a partir do trecho ou quadro-chave anterior ao ponto salvo. Pressione Y para ver do início. Os primeiros cinco segundos não geram retomada. A partir de 95% da duração, o app marca o item como assistido e oferece a opção de rever.

O Xbox salva até 2.048 filmes ou episódios quando você sai da reprodução com B ou o vídeo termina. Se o console desligar antes de sair do vídeo, a posição mais recente pode se perder. Abrir a ficha ou receber um erro antes do primeiro quadro não cria registro.

O histórico é compartilhado pelos perfis do mesmo videogame. O app tenta usar Cine360-history.bin na partição de conteúdo do HD interno. Se não puder abrir esse arquivo, usa o cache do console. Limpar o cache pode apagar o histórico nessa situação. Sem gravação, os registros duram somente a sessão. O arquivo guarda identificador do título, temporada, episódio, posição e duração. O app não envia o histórico para um servidor e o pacote não inclui esse arquivo. Para compartilhar, use o ZIP de distribuição.

## Controles

| Tela | Botões |
| --- | --- |
| Catálogo | O analógico esquerdo e as setas movem o foco. A abre detalhes. BACK alterna o histórico. LB e RB mudam de aba. LT e RT saltam dez títulos. START atualiza os lançamentos. |
| Pesquisa | X abre o teclado. Mova o foco e use A para digitar. X apaga, Y insere espaço e START pesquisa. |
| Categorias | Y abre os gêneros. LB e RB alternam entre filmes e séries. A confirma. X abre Documentários BR. Y abre Novidades. RS abre RedeCanais HD. |
| RedeCanais HD | START busca mais filmes. Y busca mais séries. B volta ao início. |
| Detalhes | A reproduz, retoma ou tenta de novo. X salva ou remove da lista. Y reinicia se houver progresso salvo. |
| Séries | LB e RB ou cima e baixo trocam a temporada. Esquerda e direita trocam o episódio. LT e RT saltam cinco episódios. A reproduz o episódio destacado. |
| Reprodução | A pausa ou continua. Cima e baixo mostram a barra. Esquerda e direita ou LB e RB saltam cerca de dez segundos, conforme o segmento ou quadro-chave disponível. |
| Voltar | B fecha o painel, interrompe a reprodução ou volta uma tela. START + BACK no menu encerra o app. |

## Carregamento

O círculo aparece na abertura do vídeo. Se faltar imagem por pelo menos 135 ms, ele volta sobre o último quadro. A pausa manual continua usando a barra do player. A prévia do primeiro quadro pode aparecer antes de o áudio começar.

Ao abrir a ficha, o Xbox pode preparar a página do Upbolt indicada em português. O endereço fica somente na memória por até 20 segundos, vinculado à opção selecionada. A reprodução valida o endereço e pode consultá-lo novamente se falhar antes do primeiro quadro.

## Imagem e som

A interface preserva a saída de vídeo do Xbox. Na reprodução HLS, a primeira opção é a de maior resolução que caiba em 1280 × 720, quando disponível. Em uma tela Full HD, o app pode subir até 1920 × 1080 após três trechos com folga. Se a rede ou a decodificação atrasar, o player tenta uma qualidade menor no próprio Upbolt. Só troca entre playlists com tempos compatíveis e quando o próximo trecho da nova qualidade está pronto. Se uma qualidade sobrecarregar o console, o app evita voltar a ela durante aquela sessão. A redução do filtro de blocos pode deixar artefatos visíveis sob carga.

A saída de 60 Hz respeita a cadência do vídeo. Um filme de 24 quadros por segundo continua com 24 imagens originais. O player usa FFmpeg para H.264 e converte AAC em estéreo de 48 kHz. O HLS precisa ser sob demanda, com segmentos MPEG-TS independentes e sem criptografia. O MP4 precisa de leitura por intervalos no servidor e tem limite de 2.147.483.647 bytes.

Em MP4, o player pede até 1 MiB na abertura. Depois tenta buscar o próximo bloco de até 2 MiB enquanto decodifica o atual. Guarda também o anterior para leituras próximas de áudio e vídeo. Em saltos longos ou quando a rede atrasa, ainda pode haver espera.

Em HLS, o player tenta adiantar quatro segmentos, ou cinco se forem curtos. Mantém até seis trechos comprimidos na memória, com limite de 24 MiB nesse cache, além dos buffers de rede. Após um salto, mostra uma prévia assim que houver imagem. Para retomar o movimento e o áudio, prepara até oito quadros. A duração do salto segue os limites dos segmentos. Saltos para trechos ainda sem dados precisam da rede. Se a retomada HLS falhar antes do primeiro quadro, o player pode ler o início do vídeo para inicializar o decodificador e tentar de novo.

## Cache e diagnóstico

Se o armazenamento permitir, Cine360-art35.bin guarda até 15,7 MiB de cartazes e Cine360-br38.bin reserva até 512 KiB para disponibilidade de até 32.768 títulos. Registros positivos duram três dias. Resultados negativos de filmes duram um dia. Os arquivos ficam na pasta do jogo ou no cache do console. Podem ser apagados com o aplicativo fechado. Nenhum deles guarda filmes, credenciais ou URLs de reprodução.

Se houver travamentos, volte com B. Copie Cine360-042.txt da pasta do XEX ou do cache antes de reabrir o aplicativo. Anote título, episódio e minuto. Em caso de tela preta, segure LB ao iniciar para testar a área original de vídeo do sistema sem sobreposição do Guia.

- First preview ms registra a primeira imagem. First video frame ms registra o início do movimento. Loading updates conta atualizações do círculo. Prepared BR source indica uso da página antecipada.
- Video width e Video height mostram a última resolução decodificada. HLS changes conta as trocas de qualidade.
- MP4 prefetch hits conta blocos adiantados. MP4 blocking reads conta leituras síncronas após abrir o arquivo. MP4 read wait ms soma as esperas nas trocas de bloco. MP4 prefetch errors conta tentativas antecipadas rejeitadas.
- HD route result registra o retorno do player do RedeCanais HD. HD listings HTTP indica a resposta da página de catálogo. HD total matches conta as associações da sessão.
- Auto route mostra a tentativa de reprodução. Os códigos 0, 1 e 2 identificam Upbolt, MixDrop e NetMirror. Route result 38 indica idioma incompatível ou sem identificação suficiente.
- Frames rendered e Late frames skipped contam os quadros exibidos e perdidos. Rebuffers conta as pausas por falta de quadros.
- Segment cache hits conta leituras do cache. Segment hits conta o uso direto de um download antecipado. Segment wait ms soma esperas em primeiro plano.
- Seek preview ms mede a primeira imagem após o comando. Seek to motion ms mede o tempo até o movimento e a retomada do áudio.
- Starved network ms soma a espera sem quadros enquanto o player aguarda dados. Pode indicar lentidão da conexão ou do servidor. Starved video ms soma a espera sem quadros fora dessa etapa. Inclui o tempo para encher a fila e decodificar.
- Longest starvation ms mostra a pausa mais longa. Slowest segment GET ms mede o download mais demorado observado. Um download lento pode passar despercebido quando há reserva de vídeo.
- History storage indica HD interno (1), cache do Xbox (2) ou memória temporária (0). History saved igual a 1 confirma a escrita após a reprodução.
- Audio decoded channels, Audio decoded Hz e Audio errors mostram canais, frequência e falhas detectadas. Amostras decodificadas não comprovam som audível.

Para capturar o menu, crie captura.txt ao lado do XEX. Cine360-042.bmp guarda a tela interna. O app consulta DNS público do Google via HTTPS se o resolvedor do Xbox falhar. As capas vêm de image.tmdb.org. Projeto independente, sem endosso do TMDB.

Consulte [os testes da 0.42](VALIDACAO-042.txt) e [as instruções para compilar](Leia-me.txt).
