# vMAR.LSS.Distribucion

[Español](README.md) · [English](README.en.md)

## Purpose

Coordinates ES/EN SDK distribution.

## Flow

```mermaid
flowchart TD
  n0["Sources"]
  n1["SDK"]
  n2["validation and sealing"]
  n0 --> n1 --> n2
```

## Dependencies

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

Place LSS repositories in sibling directories with the names shown. Transitive dependencies are required. External revisions are pinned in the existing contracts and lock files. Record LSS commits after publication.

## Python

Requires Python 3.10+, CMake 3.21+ and a C23 compiler. The interface runs the C engine without additional Python packages. Run from the project root.

```bash
python3 python/vmar_lss_distribucion.py validate
# Run scripts/validar_H12.R in R after C/SDK PASS
python3 python/vmar_lss_distribucion.py seal
```

```python
from vmar_lss_distribucion import build_sdk_consumer, query
sdk = "/absolute/path/to/build-h12/RUN/sdk"
build_sdk_consumer(sdk)
result = query("Evidence confirms improvement.", "What evidence confirms improvement?", sdk=sdk, language="en")
```

## Validation and publication

See RELEASE_ID.json for historical status and docs/VALIDACION_PUBLICACION.md for current checks. Preserve contracts and R references. Publish this directory as the repository root. The owner manages commits and publication.
