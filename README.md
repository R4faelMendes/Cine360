# Cine360 0.29 para Xbox 360 RGH

## Instalação

1. Extraia a pasta Cine360-029 em um local novo no HD ou pendrive. Mantenha a 0.28 para poder voltar.
2. Conecte o Xbox à internet. Confira a data e a hora do console.
3. Abra Cine360-029/default.xex pelo Aurora. Aguarde a lista de filmes. O catálogo é carregado automaticamente.

O app usa a API do MegaFlix diretamente no console. Não exige PC ligado, chave de API, vídeos locais ou arquivo de playlist. A disponibilidade de cada título depende dos servidores externos. O catálogo pode incluir títulos sem vídeo disponível.

## Como assistir

- No catálogo, LB e RB alternam entre Filmes, Séries e Em alta. Use as setas para escolher. A abre os detalhes.
- Nas séries, cima e baixo mudam a temporada. Esquerda e direita mudam o episódio.
- Nos detalhes, A inicia a reprodução online. O modo automático prioriza vídeo direto, Upbolt e Jodwish entre as fontes marcadas como brasileiras. A indicação da fonte não garante o idioma do áudio.
- Se falhar, pressione Y nos detalhes para mudar a fonte e A para tentar de novo. X reativa a seleção automática.
- No catálogo, Y atualiza a lista. X marca um favorito até a próxima atualização. B volta ou sai. Durante as tentativas de conexão, o cancelamento com B ocorre entre requisições.

## Diagnóstico

Se o catálogo não carregar, confira a conexão e o relógio. Use Y para repetir. Se o DNS do Xbox ficar sem resposta ou retornar o estado 1, o app tenta resolver o domínio pelo DNS público do Google via HTTPS. A consulta DNS não inclui o endereço completo do vídeo.

Se a tela ficar preta, segure LB ao iniciar para testar o modo de vídeo sem a sobreposição do Guia. No menu, START e BACK juntos encerram o app.

Se falhar, copie Cine360-029.txt antes de abrir novamente. Procure o arquivo na pasta do XEX e, se ela não permitir gravação, no cache do console. Informe o título, o episódio, a fonte e o erro exibido. O log é recriado a cada execução.

Para capturar o menu opcionalmente, crie um arquivo vazio chamado captura.txt ao lado do XEX. A captura do primeiro catálogo é gravada como Cine360-029.bmp.

## Testes

O Xenia carregou o catálogo online e reproduziu um sinal HLS de teste. As verificações das fontes consultaram playlists e cabeçalhos de segmentos. A reprodução dos filmes e o áudio em PT-BR precisam de confirmação no RGH.

Código e validação em https://github.com/R4faelMendes/Cine360/tree/v0.29
