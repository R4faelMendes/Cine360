# Cine360 0.34 para Xbox 360 RGH

Filmes e séries online, sem PC durante o uso. O menu mantém a composição em 1920 × 1080. A 0.34 escolhe automaticamente a resolução do vídeo até 1920 × 1080 e mantém o relógio do player em 60 Hz.

## Instalação

Extraia a pasta Cine360-034 no HD ou pendrive e mantenha a cópia anterior para comparação. Confira data, hora e rede do Xbox. Se a TV aceitar, configure o console para 1080p a 60 Hz e abra default.xex no Aurora.

## Catálogo contínuo

O XEX traz um índice de 24.240 títulos distintos do MegaFlix, com 16.945 filmes e 7.295 séries. O índice guarda nomes, identificadores e referências de cartazes. A reprodução consulta o serviço online. As capas são baixadas conforme a navegação, com espaço para 36 imagens na memória. A exportação não trouxe cartaz para 41 títulos.

O início e as abas Filmes e Séries acessam o índice inteiro. A busca percorre todos os títulos da sessão, sem diferenciar maiúsculas, acentos ou pontuação. A lista começa com destaques que indicaram Upbolt em PT-BR. Ao abrir, o app tenta incorporar lançamentos em segundo plano. START repete essa consulta. As novidades ficam na memória até o encerramento. A seleção por gênero recebe dados do servidor em segundo plano e amplia a lista automaticamente. A contagem pode crescer enquanto a categoria estiver aberta.

O catálogo completo aparece por padrão. BACK ativa o filtro Upbolt. O app confere fontes próximas da seleção progressivamente. O filtro pode demorar, especialmente em séries. A verificação inicial usa a primeira temporada listada e a lista de episódios é revista na abertura de cada temporada. O campo brasileiro do catálogo indica o idioma. A presença no catálogo não garante reprodução nem dublagem.

## Controles

| Tela | Botões |
| --- | --- |
| Catálogo | Setas movem o foco. A abre detalhes. LB e RB mudam de aba. LT e RT saltam dez títulos. BACK alterna o filtro Upbolt. START atualiza os lançamentos. |
| Pesquisa | X abre o teclado. Setas e A digitam. X apaga, Y insere espaço e START pesquisa. |
| Categorias | Y abre os gêneros. LB e RB alternam entre filmes e séries. A confirma. |
| Detalhes | A reproduz. Y alterna fontes quando o catálogo completo está ativo. Upbolt tem prioridade quando disponível. |
| Séries | Cima e baixo trocam a temporada. Esquerda e direita trocam o episódio. |
| Reprodução | A pausa ou continua. Cima e baixo mostram a barra. Esquerda e direita ou LB e RB saltam cerca de dez segundos, conforme o segmento ou quadro-chave disponível. |
| Voltar | B fecha o painel, interrompe a reprodução ou volta uma tela. START + BACK no menu encerra o app. |

## Reprodução

Em uma TV configurada para 1080p, use cima ou baixo durante o vídeo para conferir a resolução da fonte. Um filme em 1728 × 720 pode aparecer com barras pretas mesmo numa tela Full HD. O player preserva a proporção original. A ampliação não recupera detalhes ausentes. O aplicativo preserva a saída física escolhida no Xbox.

A seleção HLS prioriza a maior resolução H.264 compatível até 1080p. Para fontes acima de 30 fps, uma variante de 720p tem preferência sobre 1080p de alta taxa, se disponível. Até três variantes podem ser tentadas se a primeira falhar antes de reproduzir. A opção 1080p precisa existir na fonte.

O FFmpeg usa até cinco threads de decodificação. A apresentação começa com seis quadros em espera e a fila comporta doze. Em HD, o player conserva cada imagem original pelo tempo correspondente, sem misturar imagens vizinhas. Nos formatos compatíveis, duas threads convertem o quadro com VMX diretamente na memória de vídeo. Em SD, o player pode misturar imagens vizinhas entre cortes.

A TV pode atualizar a 60 Hz mesmo com um filme de 24 quadros por segundo. A taxa indicada na barra é a meta do relógio. A fluidez depende da fonte, do console e da conexão.

## Diagnóstico

Se a tela ficar preta, segure LB ao iniciar para usar a área original do sistema sem a sobreposição do Guia. Se o filme travar, volte com B e copie Cine360-034.txt da pasta do XEX ou do cache antes de reabrir o app. Informe título, episódio e minuto do problema.

- Video width e Video height mostram a resolução decodificada. Video surface indica a área usada antes da escala de saída.
- Frames rendered e Late frames skipped contam imagens originais exibidas e perdidas. Direct VMX frames e Rescaled HD frames separam a conversão vetorial da conversão alternativa.
- Clock Hz x100 dividido por 100 mede o ritmo médio do relógio em atividade. Held ticks inclui os intervalos em que o quadro continuou visível sem nova conversão.
- Rebuffers conta esperas por quadros após o início. Segment wait ms soma as esperas de rede em primeiro plano.

Para capturar o menu, crie captura.txt ao lado do XEX. Cine360-034.bmp registra a tela interna. Se o DNS do Xbox expirar ou retornar estado 1, o app consulta o domínio via DNS público do Google por HTTPS. As capas vêm de image.tmdb.org. Projeto independente, sem endosso do TMDB.
