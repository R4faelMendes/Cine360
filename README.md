# Cine360 0.30 para Xbox 360 RGH

Cliente online em português. A tela inicial mostra filmes e séries em duas fileiras de capas. O catálogo e os vídeos vêm de servidores externos. O Xbox acessa a rede diretamente, sem PC ligado.

## Instalar

Extraia a pasta Cine360-030 em um local novo. Mantenha a 0.29 como reserva. Confira a internet e a data do Xbox, abra default.xex pelo Aurora e aguarde o catálogo. As capas chegam aos poucos. Conexões lentas podem atrasar a resposta do controle enquanto uma imagem é carregada.

## Navegar

- **Início** — RB abre Filmes e LB abre Séries. As setas mudam o título. A abre os detalhes. X marca o favorito até a próxima atualização. Y atualiza.
- **Filmes e Séries** — use as setas para navegar entre os 30 itens da página. X avança uma página e Y volta uma. RT avança dez e LT volta dez. B retorna ao início.
- **Detalhes** — A reproduz. Y troca a fonte, X reativa a escolha automática. Cima e baixo mudam a temporada, esquerda e direita mudam o episódio. B volta.
- **Qualidade** — LB e RB nos detalhes escolhem a preferência de 360p, 480p, 720p ou 1080p. Comece em 720p. Para testar a saída Full HD, configure o Xbox em 1080p e selecione 1080p nos detalhes. Se engasgar, volte a 720p ou 480p. A escolha funciona em playlists HLS com várias resoluções. Uma fonte única conserva a resolução original.
- **Player** — A pausa e continua, cima ou baixo mostra a barra. Esquerda e direita ou LB e RB saltam cerca de 10 segundos. O ponto exato depende dos segmentos HLS ou quadros-chave MP4. A barra indica a resolução do vídeo recebido. B encerra.
- **Saída** — B no início ou START e BACK no menu.

## Catálogo e limites

A consulta paginada do MegaFlix retornou 30 entradas na página 500 de filmes e 30 na página 100 de séries. Não foi feita uma contagem de títulos únicos. Uma entrada pode estar indisponível, repetida ou sem faixa em português. A resolução depende de cada fonte. A interface usa capas referenciadas pelo catálogo e hospedadas em image.tmdb.org. Este projeto é independente e não tem endosso do TMDB.

A 0.29 reproduziu um filme online no RGH do usuário. A 0.30 foi testada no Xenia e no Windows. Full HD é experimental. Veja VALIDACAO-030.txt para resultados e limites dos testes.

## Diagnóstico

Se o DNS do Xbox expirar ou retornar estado 1, o app tenta resolver o domínio pelo DNS público do Google via HTTPS. Se a imagem ficar preta, segure LB ao iniciar para dispensar a sobreposição do Guia. Se algo falhar, copie Cine360-030.txt antes de reiniciar, da pasta do XEX ou do cache do console. Informe título, episódio, fonte e resolução mostrada. Para uma captura opcional do menu, crie captura.txt junto ao XEX. O arquivo de saída é Cine360-030.bmp.

## Código

Veja Leia-me.txt no repositório para compilar. O pacote do console inclui as licenças. Código da versão em https://github.com/R4faelMendes/Cine360/tree/v0.30
