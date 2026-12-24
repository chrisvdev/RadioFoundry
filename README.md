<!-- SPDX-License-Identifier: MIT -->
<!-- Copyright (c) 2026 The RadioFoundry Authors -->
<!-- Copyright (c) 2026 ChrisVDev -->

# ChrisVDev's Custom

**Español** · [English](README.en.md) · [README original de RadioFoundry](README.upstream.md)

Este repositorio es un fork personal de [RadioFoundry](https://radiofoundry.org/). Su objetivo principal es
crear una imagen personalizada para mi Baofeng DM-32UV y agregar, modificar o corregir funciones y parámetros según
mi experiencia y mis preferencias. **No es una versión oficial de RadioFoundry.**

Integraré actualizaciones del proyecto original de forma eventual. Cuando considere que un cambio está maduro,
intentaré proponerlo a RadioFoundry; sus mantenedores decidirán si lo incorporan.

## Alcance y estado

Por ahora solo dispongo de un DM-32UV. Las imágenes automáticas de este fork se compilan para ese modelo y mis
pruebas en radio se limitan a ese equipo. Si incorporo otro equipo compatible con RadioFoundry, evaluaré agregarlo a
las compilaciones y pruebas. También se puede compilar este código para otras placas compatibles, pero quien lo haga
lo usará bajo su propia responsabilidad: no he validado estos cambios en ellas.

Esta versión incluye una escala de squelch FM fijo ajustada para el DM-32UV y un squelch adaptativo **experimental**,
desactivado por defecto. Los niveles van de 0 a 9; el 0 deja abierto el squelch, el 1 es el más sensible y los
números mayores son menos sensibles. Los modos fijo y adaptativo tienen niveles independientes porque sus
sensibilidades no son equivalentes.
El adaptativo puede abrirse con ruido, perder señales débiles o no cerrar correctamente. Los ajustes fijo y adaptativo
funcionaron bien en las pruebas del propietario con una radio. La conservación de la referencia adaptativa después de
transmitir pasó pruebas en computadora, pero **todavía no se probó en la radio**.

Para probarlo, activá **Settings > Talk & listen > Adaptive squelch**. La barra superior muestra **SA** cuando el
modo adaptativo controla la recepción y hay espacio. Podés asignar teclas para activarlo o desactivarlo y para volver
a aprender el ruido. La [guía de FM](docs/user/08-fm.md#experimental-adaptive-squelch) explica los límites, el uso
del nivel fijo durante el aprendizaje y las funciones de diagnóstico.

Al actualizar desde una versión anterior de este fork, revisá y reasigná las teclas de squelch adaptativo: sus
identificadores cambiaron para coincidir con RadioFoundry y no se pueden migrar automáticamente sin ambigüedad.

## Descargar e instalar

1. Abrí las [pre-releases de este fork](https://github.com/chrisvdev/RadioFoundry/releases) y elegí la más reciente.
   Cada publicación incluye el firmware `.bin`, un manifiesto `.json`, `SHA256SUMS` y `THIRD_PARTY_NOTICES.tar.gz`.
2. Descargá los cuatro archivos en la misma carpeta y ejecutá `sha256sum --check SHA256SUMS`. No instales la imagen
   si alguna comprobación falla.
3. En el [instalador web de RadioFoundry](https://radiofoundry.org/flash/index.html), seleccioná **Use my own firmware
   build** y elegí el `.bin` descargado. Sin esa opción, el instalador ofrece versiones oficiales, no este fork.
4. Seguí las instrucciones del instalador y guardá una copia de seguridad antes de continuar. Consultá la
   [instalación](docs/user/02-installing.md) y la [referencia del DM-32UV](docs/user/23-radios.md#installing-on-the-dm-32uv)
   para conocer el cable, los pasos y las alternativas para tu equipo.

**El BIN publicado no incluye el códec AMBE.** Según la ruta de instalación, el instalador puede conservar el códec
existente o recuperarlo de un respaldo o archivo original compatible que vos proporciones. El modo de actualización
de fábrica puede borrarlo: seguí las indicaciones del instalador y tené un respaldo o archivo original compatible
disponible. Sin el códec, no hay voz DMR. No compartas el códec ni archivos de firmware originales en este repositorio.
Los pasos web de actualización de fábrica para este modelo aún no están verificados en una radio.

## Compilar y contribuir

La [guía de compilación](docs/dev/building.md) explica las herramientas y opciones. La placa de este equipo es
`dm32`; el proyecto genera una imagen sin códec y puede generar otra con el códec si el propietario aporta
localmente un archivo original compatible. No publiques esa imagen con códec.

Para proponer cambios al proyecto original, partí de una rama limpia basada en `upstream/main` y revisá el diff
antes de abrir un PR. Este fork mantiene su personalización por separado; sus cambios experimentales no son
propuestas aceptadas por RadioFoundry.

Antes de cada push a la rama custom, actualizá [CUSTOM_RELEASE_NOTES.md](CUSTOM_RELEASE_NOTES.md) con un resumen
revisado en inglés de los cambios y sus pruebas. El workflow no publica si las notas están vacías, no cambiaron o no
puede compararlas con la punta anterior de la rama. Al repetir la ejecución del mismo push se usan las mismas notas.

## Créditos y licencia

Basado en RadioFoundry, mayormente con licencia MIT; el [README original](README.upstream.md#clean-room-and-licensing)
explica las excepciones. Se conservan [LICENSE](LICENSE), [AUTHORS](AUTHORS),
[CONTRIBUTORS](CONTRIBUTORS) y los avisos de terceros. Cada release incluye los avisos aplicables a la imagen.
El logo CVD deriva del [favicon de ChrisVDev](https://chrisvdev.com/favicon.png), aportado por su propietario bajo
licencia MIT. Consultá [FORKING.md](FORKING.md) para redistribuir el código o el firmware.
