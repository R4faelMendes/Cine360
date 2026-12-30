# Cine360 0.31 para Xbox 360 RGH

Filmes e séries online em português. A interface é desenhada em 1920 × 1080 e a seleção de qualidade começa em 1080p. A imagem exibida depende da resolução do Xbox e da faixa que o servidor oferece. Nenhum PC precisa ficar ligado.

## Instalação

Extraia a pasta Cine360-031 em um local novo no HD ou pendrive. Guarde a 0.30 como reserva. Configure a saída do Xbox em 1080p se a TV aceitar. Confira internet, data e hora e abra default.xex no Aurora.

## Controles

- **B** volta ou cancela. No início, B mantém o aplicativo aberto. Para sair, aperte **START + BACK** juntos no menu.
- **Setas** movem a seleção. Segure para repetir. **A** abre os detalhes e depois inicia o vídeo.
- **LB / RB** mudam de seção. Na tela inicial, RB abre Filmes e LB abre Séries.
- **BACK** alterna entre Lançamentos e Populares. Na tela inicial, **Y** consulta o catálogo novamente e **X** marca um favorito temporário.
- **Filmes e Séries** usam páginas de até 30 títulos. X avança uma página, Y volta uma. RT e LT saltam dez páginas. O contador mostra a posição na página atual.
- **Detalhes** — Y troca de fonte e X retorna à seleção automática. LB e RB alteram a preferência de resolução. Nas séries, cima e baixo mudam a temporada. Esquerda e direita mudam o episódio.
- **Player** — A pausa ou continua. Cima ou baixo mostra a barra e a resolução recebida. Esquerda e direita ou LB e RB saltam cerca de dez segundos, conforme os segmentos HLS ou quadros-chave MP4. B interrompe a reprodução. Algumas requisições em andamento precisam terminar antes do cancelamento.

## O que mudou

O menu usa as primeiras páginas de lançamentos da API do MegaFlix. As capas são carregadas em segundo plano. O aplicativo mantém até 36 capas e 14 páginas na memória durante a sessão. Ao deixar um título selecionado, o app pode consultar detalhes antecipadamente. O player HLS tenta baixar o próximo segmento durante a reprodução do atual.

A qualidade depende das variantes disponíveis. Uma fonte que oferece somente uma resolução continua nessa resolução. Se houver perda de fluidez, escolha 720p nos detalhes. A listagem de um título não garante disponibilidade, áudio brasileiro ou Full HD.

## Diagnóstico

Em caso de falha, copie Cine360-031.txt antes de reabrir o app. Procure o arquivo na pasta do XEX ou no cache do console. Informe título, episódio, fonte e resolução recebida. Se a tela ficar preta, segure LB ao abrir para desativar a sobreposição do Guia. Para uma captura opcional do menu, crie captura.txt ao lado do XEX. Cine360-031.bmp guarda o quadro interno em 1920 × 1080.

Se o DNS do Xbox expirar ou retornar estado 1, o aplicativo consulta o domínio via DNS público do Google sobre HTTPS. Os endereços das capas vêm do catálogo e usam image.tmdb.org. Projeto independente, sem endosso do TMDB.

Resultados em VALIDACAO-031.txt e instruções de compilação em Leia-me.txt no repositório. A pasta Licencas acompanha o executável.

https://github.com/R4faelMendes/Cine360/tree/v0.31
