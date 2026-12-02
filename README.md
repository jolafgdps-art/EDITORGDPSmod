# EDITOR GDPS

Mod de Geode para Geometry Dash 2.2091 que conecta las solicitudes del juego con el servidor fijo https://gdps23.5v.pl/.

Creador: Jolaf.

## Alcance

- Reescribe solicitudes del API de Geometry Dash dirigidas a www.boomlings.com o boomlings.com bajo /database/.
- Conserva rutas y parámetros y elimina el prefijo /database porque el servidor publica sus endpoints en la raíz.
- No incluye selector ni fallback a RobTop: utiliza únicamente gdps23.5v.pl.

Al iniciar sesión, los datos de la cuenta GDPS se envían al dominio configurado. Usa únicamente una cuenta que quieras usar en ese servidor.

## Compatibilidad

- Geode SDK 6.0.0
- Geometry Dash 2.2091
- Android 64-bit y Windows 64-bit

## Compilación y descarga

GitHub Actions compila ambas plataformas y crea un ZIP que contiene el archivo .geode. En la pestaña Actions abre la ejecución de Build EDITOR GDPS y descarga el artefacto de tu plataforma.

## Release de GitHub

El workflow Release EDITOR GDPS publica la versión 1.0.0 en el repositorio con archivos .geode directos y ZIPs para Android64 y Windows x64. Para crearla, ejecuta el workflow desde Actions y usa una ejecución exitosa de Build EDITOR GDPS. No se envía al índice público de Geode.

## Distribución

El índice público de Geode no admite mods hechos para un único GDPS. Este repositorio queda preparado para compilar y distribuir los paquetes; para aparecer en el índice habría que convertirlo en compatible con varios servidores.
