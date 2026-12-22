# Expediente LSS-H12

## Distribución

SDK local 0.1.0, con bibliotecas LSS estáticas y ADTR compartida instalada desde su repositorio oficial. Incluye cabeceras, recursos ES, esquemas y configuración CMake vMAR_LSS. EN y el circuito español se construyen en etapas independientes para evitar duplicar objetivos CMake. Los recursos ingleses del piloto residen en el código del perfil.

## API y ABI

La cabecera vmar_lss/lss.h declara VMAR_LSS_ABI 1 y versión de núcleo 0.2.0. Los motores especializados conservan sus contratos de cabecera y sus versiones de hito. No se promete ABI estable para los motores especializados. ADTR mantiene su núcleo 0.3.0 y FFI 1.0 según la revisión fijada. El SDK H12 no modifica esas identidades.

El consumidor usa find_package(vMAR_LSS 0.1 CONFIG REQUIRED) y los objetivos importados vMAR_LSS::observatorio y vMAR_LSS::en. Las vistas prestadas y liberaciones se rigen por las cabeceras originales. El puente R de prueba usa .C con memoria propiedad del llamador y se limita a una consulta de comprobación.

## Procedencia

ADTR se obtiene de GitHub oficial por commit. Las revisiones H11 se registran como antecedentes y se validan en H11. El inventario de fuentes guarda SHA-256 de archivos locales, commit y estado Git cuando existen repositorios independientes. Una copia sin Git queda identificada sin commit. Los hashes de archivos no certifican procedencia remota. H01 es antecedente documental, integrado en H02.

## Puertas

Construcción e instalación CMake; consumidor externo ES/EN; intercambio R–SDK; integridad de fuentes y SDK sin cambios entre construcción y sellado. El expediente técnico se genera después de las comprobaciones. La aprobación formal corresponde al investigador. Los resultados previos H10/H11 no sustituyen las pruebas de este SDK.

## Límites

Las pruebas de interoperabilidad son de humo. La evaluación científica de H11 se conserva como piloto sintético. No se certifica estabilidad binaria entre sistemas, compiladores o versiones. El archivo binario se genera para la plataforma local. La publicación y cualquier licencia de distribución quedan bajo decisión del propietario.
