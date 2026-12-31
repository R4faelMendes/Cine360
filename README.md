# Cine360 0.37 para Xbox 360 RGH

Filmes e séries online pelo Upbolt, direto no Xbox 360. O catálogo vem do MegaFlix. O app usa a conexão do console e dispensa o PC durante a reprodução.

## Instalação

1. Extraia a pasta Cine360-037 no HD ou pendrive. Mantenha a versão anterior em outra pasta.
2. Confira data, hora e conexão do Xbox. Se a TV aceitar, configure 1080p a 60 Hz no console.
3. Abra default.xex pelo Aurora. Use A para ver os detalhes e A de novo para assistir.

## Somente Upbolt

A versão 0.37 aceita apenas links HTTPS do Upbolt e de seus subdomínios. O player prioriza PT-BR. Quando o catálogo indica apenas áudio original no Upbolt, a ficha mostra Original. O idioma é informado pelo catálogo e pode estar incorreto. O botão X na ficha alterna os idiomas quando os dois existem.

O índice interno tem 24.240 nomes, com 16.945 filmes e 7.295 séries. A lista visível começa com 146 filmes e 102 séries que indicavam Upbolt na consulta de metadados. A disponibilidade muda. O título pode sair do ar, apresentar erro de rede ou usar um formato incompatível. Os links de outros serviços não identificam arquivos no Upbolt. O app não transfere vídeos entre servidores.

A busca percorre todo o índice e verifica os resultados em segundo plano. A lista cresce conforme o app encontra links do Upbolt. A navegação por abas também verifica títulos adiante. Em séries, o app procura a primeira temporada disponível entre até 32 e filtra os episódios a cada consulta. A busca pode levar mais tempo quando há várias temporadas. START atualiza os lançamentos e libera uma nova consulta de itens antes indisponíveis.

Na tela inicial o app também confere até 60 títulos adicionais por abertura ou atualização, aos poucos. A pesquisa e a navegação perto do fim da lista podem disparar mais consultas. A contagem inclui somente títulos para os quais já apareceu Upbolt. Não há evidência de 20 mil títulos com esse provedor.

## Histórico neste Xbox

Pressione BACK no catálogo para ver os títulos reproduzidos, do mais recente para o mais antigo. A barra no cartaz mostra o progresso. Uma série ocupa um cartaz e guarda a posição de cada episódio. A ficha tenta selecionar a última temporada e o último episódio vistos. Pressione A para retomar a partir do trecho ou quadro-chave anterior ao ponto salvo. Pressione Y para ver do início. Os primeiros cinco segundos não geram retomada. A partir de 95% da duração, o app marca o item como assistido e oferece a opção de rever.

O Xbox salva até 2.048 filmes ou episódios quando você sai da reprodução com B ou o vídeo termina. Se o console desligar antes de sair do vídeo, a posição mais recente pode se perder. Abrir a ficha ou receber um erro antes do primeiro quadro não cria registro.

O histórico é compartilhado pelos perfis do mesmo videogame. O app tenta usar Cine360-history.bin na partição de conteúdo do HD interno. Se não puder abrir esse arquivo, usa o cache do console. Limpar o cache pode apagar o histórico nessa situação. Sem gravação, os registros duram somente a sessão. O arquivo guarda identificador do título, temporada, episódio, posição e duração. O app não envia o histórico para um servidor e o pacote não inclui esse arquivo. Para compartilhar, use o ZIP de distribuição.

## Controles

| Tela | Botões |
| --- | --- |
| Catálogo | Setas movem o foco. A abre detalhes. BACK alterna o histórico. LB e RB mudam de aba. LT e RT saltam dez títulos. START atualiza os lançamentos. |
| Pesquisa | X abre o teclado. Setas e A digitam. X apaga, Y insere espaço e START pesquisa. |
| Categorias | Y abre os gêneros. LB e RB alternam entre filmes e séries. A confirma. |
| Detalhes | A reproduz, retoma ou tenta de novo. Y reinicia se houver progresso salvo. X troca entre PT-BR e Original quando ambos estão disponíveis. |
| Séries | LB e RB ou cima e baixo trocam a temporada. Esquerda e direita trocam o episódio. LT e RT saltam cinco episódios. A reproduz o episódio destacado. |
| Reprodução | A pausa ou continua. Cima e baixo mostram a barra. Esquerda e direita ou LB e RB saltam cerca de dez segundos, conforme o segmento ou quadro-chave disponível. |
| Voltar | B fecha o painel, interrompe a reprodução ou volta uma tela. START + BACK no menu encerra o app. |

## Imagem e som

A interface preserva a saída de vídeo do Xbox. Na reprodução HLS, a primeira opção é a de maior resolução que caiba em 1280 × 720, quando disponível. Em uma tela Full HD, o app pode subir até 1920 × 1080 após três trechos com folga. Se a rede ou a decodificação atrasar, o player tenta uma qualidade menor no próprio Upbolt. Só troca entre playlists com tempos compatíveis e quando o próximo trecho da nova qualidade está pronto. Se uma qualidade sobrecarregar o console, o app evita voltar a ela durante aquela sessão. A redução do filtro de blocos pode deixar artefatos visíveis sob carga.

A saída de 60 Hz respeita a cadência do vídeo. Um filme de 24 quadros por segundo continua com 24 imagens originais. O player usa FFmpeg para H.264 e converte AAC em estéreo de 48 kHz. O HLS precisa ser sob demanda, com segmentos MPEG-TS independentes e sem criptografia. MP4 requer suporte a leitura por intervalo no servidor.

O player tenta adiantar três segmentos, ou quatro se forem curtos. Mantém até seis trechos comprimidos na memória, com limite de 24 MiB nesse cache, além dos buffers de rede. Após um salto, mostra uma prévia assim que houver imagem. Para retomar o movimento e o áudio, prepara até oito quadros. A duração do salto segue os limites dos segmentos. Saltos para trechos ainda sem dados precisam da rede. Se a retomada HLS falhar antes do primeiro quadro, o player pode ler o início do vídeo para inicializar o decodificador e tentar de novo.

## Cache e diagnóstico

Se o armazenamento permitir, Cine360-art35.bin guarda até 15,7 MiB de cartazes e Cine360-up37.bin reserva até 512 KiB para disponibilidade de até 32.768 títulos. Registros positivos duram três dias. Resultados negativos de filmes duram um dia. Os arquivos ficam na pasta do jogo ou no cache do console. Podem ser apagados com o aplicativo fechado. Nenhum deles guarda filmes, credenciais ou URLs de reprodução.

Se houver travamentos, volte com B. Copie Cine360-037.txt da pasta do XEX ou do cache antes de reabrir o aplicativo. Anote título, episódio e minuto. Em caso de tela preta, segure LB ao iniciar para testar a área original de vídeo do sistema sem sobreposição do Guia.

- Video width e Video height mostram a última resolução decodificada. HLS changes conta as trocas de qualidade.
- Frames rendered e Late frames skipped contam os quadros exibidos e perdidos. Rebuffers conta as pausas por falta de quadros.
- Segment cache hits conta leituras do cache. Segment hits conta o uso direto de um download antecipado. Segment wait ms soma esperas em primeiro plano.
- Seek preview ms mede a primeira imagem após o comando. Seek to motion ms mede o tempo até o movimento e a retomada do áudio.
- Starved network ms soma a espera sem quadros enquanto o player aguarda dados. Pode indicar lentidão da conexão ou do servidor. Starved video ms soma a espera sem quadros fora dessa etapa. Inclui o tempo para encher a fila e decodificar.
- Longest starvation ms mostra a pausa mais longa. Slowest segment GET ms mede o download mais demorado observado. Um download lento pode passar despercebido quando há reserva de vídeo.
- History storage indica HD interno (1), cache do Xbox (2) ou memória temporária (0). History saved igual a 1 confirma a escrita após a reprodução.
- Audio decoded channels, Audio decoded Hz e Audio errors mostram canais, frequência e falhas detectadas. Amostras decodificadas não comprovam som audível.

Para capturar o menu, crie captura.txt ao lado do XEX. Cine360-037.bmp guarda a tela interna. O app consulta DNS público do Google via HTTPS se o resolvedor do Xbox falhar. As capas vêm de image.tmdb.org. Projeto independente, sem endosso do TMDB.

Consulte [os testes da 0.37](VALIDACAO-037.txt) e [as instruções para compilar](Leia-me.txt).
