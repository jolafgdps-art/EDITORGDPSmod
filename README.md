# EDITOR GDPS

Mod de Geode para Geometry Dash 2.2091 que conecta las solicitudes del juego con el servidor fijo gdps23.5v.pl.

Creador: Jolaf.

## Alcance

- Reescribe solicitudes del API de Geometry Dash dirigidas a www.boomlings.com o boomlings.com bajo /database/.
- Reemplaza el prefijo /database/ por https://gdps23.5v.pl/////////////// y conserva el endpoint y los parámetros originales.
- No incluye selector ni fallback a RobTop: utiliza únicamente gdps23.5v.pl.

Al iniciar sesión, los datos de la cuenta GDPS se envían al dominio configurado. Usa únicamente una cuenta que quieras usar en ese servidor.

## Compatibilidad

- Geode SDK 6.0.0
- Geometry Dash 2.2091
- Android 64-bit y Windows 64-bit

## Compilación y descarga

GitHub Actions compila Android64 y Windows x64 y también combina sus bibliotecas en un único archivo instalable: `jolafgdps.editor-gdps-2.2091.geode`. Descarga el artefacto `EditorGDPS-Universal-2.2091` desde una ejecución exitosa de Build EDITOR GDPS. El paquete conserva `mod.json`, `logo.png` y los metadatos del mod junto con las bibliotecas de ambas plataformas.

También se conservan los artefactos separados de cada compilación para diagnóstico.

## Release de GitHub

El workflow Release EDITOR GDPS puede publicar la versión 1.0.0 con el `.geode` universal y los paquetes específicos de cada plataforma. Para crearla, ejecuta el workflow desde Actions y usa el ID de una ejecución exitosa de Build EDITOR GDPS. No se envía al índice público de Geode.

## Distribución

El índice público de Geode no admite mods hechos para un único GDPS. Este repositorio queda preparado para compilar y distribuir los paquetes; para aparecer en el índice habría que convertirlo en compatible con varios servidores.
