# vMAR.LSS.Distribucion

[Español](README.md) · [English](README.en.md)

## Función

Coordina la distribución del SDK ES/EN.

## Flujo

```mermaid
flowchart TD
  n0["Fuentes"]
  n1["SDK"]
  n2["validación y sellado"]
  n0 --> n1 --> n2
```

## Dependencias

- [vMAR.LSS](https://github.com/RubenMoreValencia/vMAR.LSS)
- [vMAR.LSS.ES](https://github.com/RubenMoreValencia/vMAR.LSS.ES)
- [vMAR.LSS.Lexico](https://github.com/RubenMoreValencia/vMAR.LSS.Lexico)
- [vMAR.LSS.PLN](https://github.com/RubenMoreValencia/vMAR.LSS.PLN)
- [vMAR.LSS.UDTMT](https://github.com/RubenMoreValencia/vMAR.LSS.UDTMT)
- [vMAR.LSS.ADTR.Textual](https://github.com/RubenMoreValencia/vMAR.LSS.ADTR.Textual)
- [vMAR.LSS.Expansion](https://github.com/RubenMoreValencia/vMAR.LSS.Expansion)
- [vMAR.LSS.ObservatorioSemantico](https://github.com/RubenMoreValencia/vMAR.LSS.ObservatorioSemantico)
- [vMAR.LSS.Multilingue](https://github.com/RubenMoreValencia/vMAR.LSS.Multilingue)
- [vMAR.LSS.EN](https://github.com/RubenMoreValencia/vMAR.LSS.EN)
- [vMAR.LSS.Validacion](https://github.com/RubenMoreValencia/vMAR.LSS.Validacion)
- [vMAR.ADTR](https://github.com/RubenMoreValencia/vMAR.ADTR)

Ubica los repositorios LSS como carpetas hermanas con los nombres indicados. Se requieren las dependencias transitivas. Las revisiones externas se fijan en los contratos y archivos lock existentes. Registra los commits LSS después de publicar.

## Python

Requiere Python 3.10+, CMake 3.21+ y un compilador C23. La interfaz ejecuta el motor C sin paquetes Python adicionales. Ejecuta desde la raíz del proyecto.

```bash
python3 python/vmar_lss_distribucion.py validate
# Ejecutar scripts/validar_H12.R en R tras C/SDK PASS
python3 python/vmar_lss_distribucion.py seal
```

```python
from vmar_lss_distribucion import build_sdk_consumer, query
sdk = "/absolute/path/to/build-h12/RUN/sdk"
build_sdk_consumer(sdk)
result = query("Evidence confirms improvement.", "What evidence confirms improvement?", sdk=sdk, language="en")
```

## Validación y publicación

Consulta RELEASE_ID.json para el estado histórico y docs/VALIDACION_PUBLICACION.md para las comprobaciones actuales. Conserva los contratos y referencias R. Publica el contenido de esta carpeta como raíz del repositorio. Los commits y la publicación corresponden al propietario.
