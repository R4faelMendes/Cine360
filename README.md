# Cine360 0.32 para Xbox 360 RGH

Filmes e séries online, sem PC durante a reprodução. A interface usa uma tela interna de 1920 × 1080 e letras Manrope rasterizadas em cada tamanho. O Xbox deve estar configurado para 1080p se a TV suportar.

## Teste rápido

Extraia a pasta Cine360-032 no HD ou pendrive, separada da versão anterior. Confira a rede, a data e a hora. Abra default.xex pelo Aurora.

Para comparar com a 0.28, abra os detalhes do mesmo filme, aperte **X** até aparecer **Modo fluido** e depois aperte **A**. Para comparar com o modo padrão, volte com B e aperte X novamente nos detalhes. Cima ou baixo durante a reprodução mostra a resolução recebida. A indicação **Leve** na barra significa que o vídeo é convertido em 640 × 360.

## Controles

| Tela | Botões |
| --- | --- |
| Catálogo | Setas movem o foco. A abre detalhes. LB e RB mudam de aba. LT e RT mudam de página. START atualiza o início. |
| Fontes | BACK alterna entre só Upbolt PT-BR e todas as fontes. No catálogo completo, Y nos detalhes troca a fonte. |
| Busca | X abre o teclado. Setas escolhem a tecla. A digita, X apaga, Y insere espaço e START pesquisa. A busca mostra até 30 resultados por consulta. |
| Categorias | Y abre os gêneros. LB e RB alternam entre filmes e séries. A confirma. |
| Detalhes | X alterna entre Fluido 0.28 e Full HD adaptável. LB e RB selecionam a qualidade preferida. A inicia o vídeo. |
| Séries | Cima e baixo trocam de temporada. Esquerda e direita trocam de episódio. |
| Reprodução | A pausa ou retoma. Esquerda e direita ou LB e RB saltam cerca de dez segundos. O salto depende dos segmentos ou quadros-chave disponíveis. |
| Voltar e sair | B fecha o painel, interrompe o vídeo ou volta uma tela. No início, B mantém o app aberto. START + BACK no menu encerra o app. |

## Disponibilidade

O app inicia com seis filmes e cinco séries em que o catálogo indicou Upbolt no campo brasileiro. Confere outros itens da página em segundo plano e consulta os detalhes ao abrir. A verificação de séries considera a primeira temporada listada. Ao carregar uma temporada, o filtro mantém somente os episódios com Upbolt. Uma página pode ficar vazia durante a verificação ou quando nenhuma fonte corresponder. Use BACK para ver todas as fontes, inclusive títulos sem Upbolt.

O filtro depende dos dados do servidor. A indicação PT-BR vem do catálogo. A disponibilidade dos arquivos, a faixa de áudio, a qualidade e a velocidade podem variar.

## Vídeo

A preferência inicial é 1080p. O modo Fluido usa a prioridade de variantes leves da 0.28. Uma fonte com uma única variante continua enviando o arquivo na resolução original. O player converte fontes de até 640 × 360 diretamente na superfície leve. Se perder três apresentações em um bloco de doze quadros, também reduz o custo da conversão até o fim dessa reprodução. Isso preserva a resolução do menu. A decodificação de um arquivo HD ainda pode pesar no console.

## Diagnóstico

Se a tela ficar preta, segure LB ao iniciar para usar a resolução original do sistema sem a sobreposição do Guia. Se o filme travar, volte com B e copie Cine360-032.txt da pasta do XEX ou do cache antes de abrir de novo. Informe o título, episódio, qualidade e minuto do problema. O log registra tempo de espera dos segmentos, quadros atrasados e largura de conversão. Uma requisição em andamento pode levar alguns segundos para terminar.

Para capturar o menu, crie captura.txt ao lado do XEX. Cine360-032.bmp registra a composição interna. Se o DNS do Xbox expirar ou retornar estado 1, o app consulta o domínio via DNS público do Google por HTTPS. As capas são obtidas de image.tmdb.org. Projeto independente, sem endosso do TMDB.
