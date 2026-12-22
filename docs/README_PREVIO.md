# vMAR.LSS.Distribucion — LSS-H12

Kit de aceptación local y distribución versionada del ecosistema LSS. H11 fue aprobado por el investigador. H12 queda pendiente de aceptación.

## Estructura

Extraer vMAR.LSS.Distribucion como directorio hermano de los proyectos LSS ya validados. Se requieren vMAR.LSS, vMAR.LSS.ES, vMAR.LSS.Lexico, vMAR.LSS.PLN, vMAR.LSS.UDTMT, vMAR.LSS.ADTR.Textual, vMAR.LSS.Expansion, vMAR.LSS.ObservatorioSemantico, vMAR.LSS.Multilingue, vMAR.LSS.EN y vMAR.LSS.Validacion. El directorio debe contener las fuentes realmente aprobadas, incluidas las correcciones H05-R1 y H10.

ADTR se obtiene desde GitHub oficial en una copia privada de construcción fijada por commit. Se requieren Git, CMake 3.21+, clang compatible con C23, Python 3 y R. No se publican repositorios.

## Lion C

Desde la raíz de este proyecto ejecutar

    cd /Users/rubenmorevalencia/Desktop/vMAR_LSS_Proyecto/vMAR.LSS.Distribucion
    bash scripts/validar_h12.sh

El script construye e instala el SDK ES/EN y ADTR en una ejecución nueva bajo build-h12. Ejecuta un consumidor C externo. Una ejecución correcta termina con C/SDK PASS. Si las fuentes están en otro directorio, definir LSS_ROOT con la ruta absoluta antes de ejecutar. Se puede definir CC para elegir compilador.

## RStudio

    setwd("/Users/rubenmorevalencia/Desktop/vMAR_LSS_Proyecto/vMAR.LSS.Distribucion")
    source("scripts/validar_H12.R", encoding = "UTF-8")

R carga el puente de la última ejecución, consulta ES/EN y registra R_PASS.txt.

## Sellar el expediente

Después de ambas validaciones, desde Lion C

    bash scripts/sellar_h12.sh

El sellado verifica integridad y genera release-h12/<ejecución> con SDK comprimido, inventario API, fuentes, registros, aceptación técnica y SHA256SUMS. Verificar con shasum -a 256 -c SHA256SUMS desde ese directorio. El sellado no realiza commits ni publica.

Para un directorio de fuentes distinto, mantener LSS_ROOT también durante el sellado. Si cambian fuentes o SDK, iniciar una nueva ejecución. Conservar el expediente generado para la decisión formal.

## Consumo

Extraer el archivo SDK y configurar un consumidor CMake con CMAKE_PREFIX_PATH apuntando al directorio sdk. Consultar consumer/CMakeLists.txt. El SDK contiene bibliotecas estáticas LSS y ADTR compartida para el sistema y arquitectura de construcción. En macOS y Linux comprobar las rutas de carga del sistema al mover el SDK.

## Documentación

docs/ALCANCE_H12.md describe contratos, limitaciones y puertas de aceptación. docs/proveedores.lock registra revisiones oficiales. Los commits locales de los proyectos LSS se inventarían durante la ejecución cuando existen.
