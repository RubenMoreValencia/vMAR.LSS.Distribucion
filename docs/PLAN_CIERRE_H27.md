# H27 · Integración científica y distribución local
Estado candidato. Fuentes de los motores conservadas en carpetas hermanas. La distribución usa las revisiones locales del investigador.
## Verificación
Construir H27 en Release y Debug con ASan/UBSan. Ejecutar CTest y corpus ES/EN con R. Revisar errores, resultados, exportaciones y posiciones. Instalar bibliotecas y consumidor en un prefijo limpio y ejecutar el consumidor instalado.
## Contratos y límites
H25 y H26 tienen aceptación local acotada. La recuperación textual parcial carece de resolución de correferencia. H26 usa reglas de solapamiento y corpus sintético. El caso de expansión ES requiere revisión. La aceptación H27 queda pendiente del propietario tras ejecutar las pruebas.
## Distribución
INVENTARIO_H27.json conserva dependencias base, versiones de origen y HEAD cuando existe Git local. MANIFIESTO_H27.sha256 cubre los archivos de la distribución. Las dependencias opcionales de aprendizaje requieren sus proveedores oficiales fijados por separado. La revisión de dependencias efectivas se realiza en CMake.
Se sustituye sprintf por snprintf en la copia de Expansion si coincide el patrón auditado. No cambia la interfaz pública. Las carpetas originales permanecen intactas.
