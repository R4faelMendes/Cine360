# Cine360 0.35 para Xbox 360 RGH

Filmes e séries online, sem PC durante o uso. O menu mantém a composição em 1920 × 1080. A 0.35 escolhe automaticamente a resolução do vídeo até 1920 × 1080 e mantém o relógio do player em 60 Hz.

## Instalação

Extraia a pasta Cine360-035 no HD ou pendrive e mantenha a cópia anterior para comparação. Confira data, hora e rede do Xbox. Se a TV aceitar, configure o console para 1080p a 60 Hz e abra default.xex no Aurora.

## Catálogo contínuo

O XEX traz um índice de 24.240 títulos distintos do MegaFlix, com 16.945 filmes e 7.295 séries. O índice guarda nomes, identificadores e referências de cartazes. A reprodução consulta o serviço online. O início mostra duas fileiras de oito cartazes verticais. As capas são baixadas conforme a navegação. O app mantém 48 miniaturas na memória e busca uma imagem maior nos detalhes. Se puder gravar, salva até 15,7 MiB de imagens no arquivo Cine360-art35.bin na pasta do app ou no cache. Você pode apagar esse arquivo com o app fechado. A exportação não trouxe cartaz para 41 títulos.

O início e as abas Filmes e Séries acessam o índice inteiro. A busca percorre todos os títulos da sessão, sem diferenciar maiúsculas, acentos ou pontuação. A lista começa com destaques que indicaram Upbolt em PT-BR. Ao abrir, o app tenta incorporar lançamentos em segundo plano. START repete essa consulta. As novidades ficam na memória até o encerramento. A seleção por gênero recebe dados do servidor em segundo plano e amplia a lista automaticamente. A contagem pode crescer enquanto a categoria estiver aberta.

O catálogo completo aparece por padrão. BACK ativa o filtro Upbolt. O app confere fontes próximas da seleção progressivamente. O filtro pode demorar, especialmente em séries. A verificação inicial usa a primeira temporada listada e a lista de episódios é revista na abertura de cada temporada. O app consulta os campos de idioma informados pelo catálogo. Dá preferência a PT-BR e tenta as demais fontes se uma falhar antes do primeiro quadro. Se faltar uma opção brasileira, pode usar o áudio indicado como Original. O filtro BACK restringe a seleção ao Upbolt PT-BR. Os rótulos não confirmam o idioma da faixa. Não há legendas automáticas. A presença no catálogo não garante reprodução nem dublagem.

## Controles

| Tela | Botões |
| --- | --- |
| Catálogo | Setas movem o foco. A abre detalhes. LB e RB mudam de aba. LT e RT saltam dez títulos. BACK alterna o filtro Upbolt. START atualiza os lançamentos. |
| Pesquisa | X abre o teclado. Setas e A digitam. X apaga, Y insere espaço e START pesquisa. |
| Categorias | Y abre os gêneros. LB e RB alternam entre filmes e séries. A confirma. |
| Detalhes | A reproduz ou consulta novamente se não houver fonte. Y alterna as fontes. X troca entre PT-BR e Original quando ambos estão disponíveis. Upbolt tem prioridade na seleção automática. |
| Séries | LB e RB ou cima e baixo trocam a temporada. Esquerda e direita trocam o episódio. LT e RT saltam cinco episódios. A reproduz o episódio destacado. |
| Reprodução | A pausa ou continua. Cima e baixo mostram a barra. Esquerda e direita ou LB e RB saltam cerca de dez segundos, conforme o segmento ou quadro-chave disponível. |
| Voltar | B fecha o painel, interrompe a reprodução ou volta uma tela. START + BACK no menu encerra o app. |

## Reprodução

Os saltos HLS usam o tempo do quadro visível. O app baixa o segmento seguinte em segundo plano e mantém até quatro segmentos recentes na memória, com limite total de 18 MiB. Esses dados são liberados ao terminar a reprodução ou mudar de variante. Se o trecho não estiver disponível, o salto precisa aguardar a rede.

O player converte AAC multicanal, inclusive 5.1 a 24 kHz, em estéreo a 48 kHz para o Xbox. No HLS, verifica se o primeiro segmento gera amostras decodificáveis. No MP4, procura uma faixa AAC compatível. A seleção automática pode tentar outra variante ou fonte quando o áudio falhar na abertura. Um link listado pode expirar, exigir um navegador ou não oferecer áudio compatível.

Em uma TV configurada para 1080p, use cima ou baixo durante o vídeo para conferir a resolução da fonte. Um filme em 1728 × 720 pode aparecer com barras pretas mesmo numa tela Full HD. O player preserva a proporção original. A ampliação não recupera detalhes ausentes. O aplicativo preserva a saída física escolhida no Xbox.

A seleção HLS prioriza a maior resolução H.264 compatível até 1080p. Para fontes acima de 30 fps, uma variante de 720p tem preferência sobre 1080p de alta taxa, se disponível. Até três variantes podem ser tentadas se a primeira falhar antes de reproduzir. A opção 1080p precisa existir na fonte.

O FFmpeg usa até cinco threads de decodificação. A apresentação começa com seis quadros em espera e a fila comporta doze. Em HD, o player conserva cada imagem original pelo tempo correspondente, sem misturar imagens vizinhas. Nos formatos compatíveis, duas threads convertem o quadro com VMX diretamente na memória de vídeo. Em SD, o player pode misturar imagens vizinhas entre cortes.

A TV pode atualizar a 60 Hz mesmo com um filme de 24 quadros por segundo. A taxa indicada na barra é a meta do relógio. A fluidez depende da fonte, do console e da conexão.

## Diagnóstico

Se a tela ficar preta, segure LB ao iniciar para usar a área original do sistema sem a sobreposição do Guia. Se o filme travar, volte com B e copie Cine360-035.txt da pasta do XEX ou do cache antes de reabrir o app. Informe título, episódio e minuto do problema.

- Video width e Video height mostram a resolução decodificada. Video surface indica a área usada antes da escala de saída.
- Frames rendered e Late frames skipped contam imagens originais exibidas e perdidas. Direct VMX frames e Rescaled HD frames separam a conversão vetorial da conversão alternativa.
- Clock Hz x100 dividido por 100 mede o ritmo médio do relógio em atividade. Held ticks inclui os intervalos em que o quadro continuou visível sem nova conversão.
- Seek to first picture ms mede o tempo após o encerramento da apresentação anterior até o primeiro quadro do salto. Seek cache or prefetch indica acesso à rede em primeiro plano (0), antecipação (1) ou memória (2).
- Audio channels e Audio Hz mostram a configuração decodificada. Audio errors conta falhas de leitura ou decodificação. A existência de amostras não garante som audível.
- Rebuffers conta esperas por quadros após o início. Segment wait ms soma as esperas de rede em primeiro plano.

Para capturar o menu, crie captura.txt ao lado do XEX. Cine360-035.bmp registra a tela interna. Se o DNS do Xbox expirar ou retornar estado 1, o app consulta o domínio via DNS público do Google por HTTPS. As capas vêm de image.tmdb.org. Projeto independente, sem endosso do TMDB.
