# Jolaf GDPS

Mod de Geode para Geometry Dash 2.2091 que conecta las solicitudes del juego con el servidor fijo https://gdps23.5v.pl/.

## Alcance

- Reescribe solicitudes del API de Geometry Dash dirigidas a www.boomlings.com o boomlings.com bajo /database/.
- Conserva la ruta y los parámetros, y elimina el prefijo /database porque el servidor publica sus endpoints en la raíz.
- No incluye selector de servidores ni fallback a RobTop.
- El creador del mod es Jolaf.

Al iniciar sesión, los datos de la cuenta GDPS se envían al dominio configurado. Usa únicamente una cuenta que quieras usar en ese servidor.

## Compatibilidad y compilación

- Geode SDK 6.0.0
- Geometry Dash 2.2091
- Android 64-bit y Windows 64-bit

Cada push ejecuta GitHub Actions. Al terminar, abre la ejecución del workflow, descarga el artefacto de la plataforma y extrae el archivo .geode del ZIP.

## Instalación

Descarga el ZIP correspondiente a tu plataforma desde Actions → Build Jolaf GDPS, descomprímelo y coloca el archivo .geode en la carpeta de mods de Geode.
