# Arte do Cine360

![Capa com verso e lombada](PNG/Capa.png)

O XEX já inclui a marca do cabeçalho. Para a biblioteca do Aurora, veja [as instruções de instalação](Instalar-Aurora.txt). A pasta Aurora contém os dois arquivos de arte do título 434E5001. A pasta PNG contém os originais em PNG e os vetores em SVG.

## Recriar a arte

Dentro de gerador, com Node.js e Rust instalados, execute os comandos abaixo.

```sh
npm install
npm run build
cargo run --release
```

O gerador em JavaScript usa os traçados do símbolo e da tipografia para produzir a máscara do aplicativo, o banner, o ícone e a capa. A arte panorâmica foi gerada com o ImageGen integrado. A fonte Manrope acompanha a licença OFL. O utilitário Rust usa o [codec do Aurora Asset Editor](https://github.com/XboxUnity/AuroraAssetEditor/tree/3e7dc1e0de5878b5b755980cdf7d367759024ac9/crates/aurora-asset) para gerar e decodificar os arquivos do Aurora.

Os resultados ficam em build. Para atualizar a marca, copie brand42.h para work/title42, na raiz do projeto. Recompile o XEX. Para mudanças nas dimensões ou nas cores, confira também a função drawBrand42 em hints40.h.
