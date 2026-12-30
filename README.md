# Cine360 0.28 para Xbox 360 RGH

## Primeiro teste

Extraia as duas pastas em um local novo. Mantenha a versão anterior intacta.

1. Abra `Cores-028/default.xex` no Aurora. O teste deve mostrar quatro barras verticais em vermelho, verde, azul e branco. Ele pede a volta ao painel após cerca de dez segundos ou ao apertar B. Não usa catálogo, rede, JavaScript, áudio nem a fila do Guia Xbox.
2. Abra `Cine360-028/default.xex` normalmente. Espere o menu. Para sair do menu, pressione B na tela inicial ou segure START e BACK juntos.
3. Se apenas o teste de cores funcionar, segure LB logo após iniciar o Cine360. Mantenha LB pressionado até aparecer o menu. Esse modo dispensa a fila do Guia Xbox e preserva o catálogo e o player. O Guia pode ficar invisível nesse modo. Use B para sair.

Se a tela continuar preta, copie **Cores-028.txt** e **Cine360-028.txt** das respectivas pastas antes de repetir o teste. Informe se as barras apareceram e se o Aurora voltou. Mande os arquivos .txt gerados no console. O Leia-me contém instruções fixas.

## Diagnóstico da tela

O aplicativo preenche a tabela de cores, desenha na resolução do sistema e atualiza o endereço da imagem em dois conjuntos de registradores. Uma fila sem progresso desativa a composição do Guia em vez de encerrar o app. O primeiro quadro é publicado antes dos comandos do Guia. Ao sair, o título restaura a superfície anterior e devolve o vídeo ao sistema.

A linha `21 LUT pronta` indica confirmação da tabela de cores. As linhas 24 e 25 registram a resposta do controlador de tela. A linha 27 marca 60 quadros do menu. A linha 83 indica retorno da chamada de encerramento do vídeo. A linha 90 registra o pedido de saída. Nenhuma dessas linhas prova a imagem na TV.

O log é recriado a cada execução. O app tenta a pasta do XEX e depois cache: se a primeira estiver bloqueada. Para uma captura opcional, crie um arquivo vazio chamado `captura.txt` na pasta do Cine360. Só o primeiro menu local é lido da memória do próprio app, antes de abrir a rede. O resultado é `Cine360-028.bmp`. O pacote vem com a captura desativada.

## Catálogo

Y na tela inicial consulta o catálogo. A abre os detalhes. Nos detalhes, A tenta as fontes do item, RB tenta Vidnest com alternativas em caso de falha, e o clique no analógico direito tenta Upbolt. Esta versão prioriza o vídeo de inicialização. A falha de conexão com o Vidnest e o áudio PT-BR continuam sem confirmação no console.

## Validação

No Xenia com Direct3D 12, o app permaneceu aberto durante 25 segundos e o emulador registrou 929 trocas de quadro. Em outro teste, a captura do primeiro quadro mostrou o menu. O Xenia não confirmou o preenchimento da tabela de cores nem a aplicação dos registradores da tela. O teste de cores registrou a devolução do vídeo e o pedido de saída. Falta verificar imagem na TV, Guia, volta ao Aurora e reprodução no RGH.
