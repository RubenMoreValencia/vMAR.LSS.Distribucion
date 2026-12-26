# Construcción H27 desde la raíz de la distribución
Desde Terminal, defina RAIZ como la ruta de esta distribución.
```bash
H27="$RAIZ/vMAR.LSS.Distribucion/h27"
H26="$RAIZ/vMAR.LSS.ObservatorioSemantico/h26"
cmake -S "$H27" -B "$HOME/Downloads/vmar-h27-build" \
 -DLSS_ROOT="$RAIZ" -DH26_DIR="$H26" -DCMAKE_BUILD_TYPE=Release \
 -DCMAKE_INSTALL_PREFIX="$HOME/Downloads/vmar-h27-install"
cmake --build "$HOME/Downloads/vmar-h27-build" --parallel
ctest --test-dir "$HOME/Downloads/vmar-h27-build" --output-on-failure
cmake --install "$HOME/Downloads/vmar-h27-build"
```
El consumidor instalado recibe la ruta de recursos ES, idioma, documento y pregunta.
