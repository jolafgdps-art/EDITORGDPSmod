# EDITOR GDPS

Mod de Geode para Geometry Dash 2.2091 que permite alternar entre los servidores oficiales de RobTop y EDITOR GDPS.

Creador: Jolaf.

## Alcance

- El botón «S» del menú abre «Cambiar servidores» y permite elegir RobTop o EDITOR GDPS.
- RobTop conserva la partida guardada existente.
- EDITOR GDPS utiliza un perfil independiente: empieza vacío la primera vez y luego conserva su propia partida y sesión.
- Los cambios de servidor reinician el juego para cargar el perfil y destino correctos.
- Solo en el perfil GDPS, reescribe solicitudes a www.boomlings.com o boomlings.com bajo /database/ y las dirige a gdps23.5v.pl.

Al iniciar sesión en EDITOR GDPS, los datos de esa cuenta se envían a gdps23.5v.pl. Usa únicamente una cuenta que quieras utilizar en ese servidor.

## Compatibilidad

- Geode SDK 6.0.0
- Geometry Dash 2.2091
- Android 64-bit y Windows 64-bit

## Compilación y descarga

GitHub Actions compila Android64 y Windows x64 y combina ambas bibliotecas en el archivo universal instalable `jolafgdps.editor-gdps-2.2091.geode`. El flujo también publica el `.geode` como artefacto de compilación para descargar.

También se conservan los artefactos separados de cada compilación para diagnóstico.

## Release de GitHub

El workflow Release EDITOR GDPS puede publicar la versión 1.1.0 con el `.geode` universal y los paquetes específicos de cada plataforma. Para crearla, ejecuta el workflow desde Actions y usa el ID de una ejecución exitosa de Build EDITOR GDPS. No se envía al índice público de Geode.

## Distribución

El índice público de Geode no admite mods hechos para un único GDPS. Esta versión solo ofrece RobTop y gdps23.5v.pl.
