# Instalación en macOS (Intel y Apple Silicon)

El workflow de GitHub Actions compila un binario **Universal (`x86_64` + `arm64`)** a partir de macOS 11.0 y genera:
- `Instalador_Pultec-1A_Lilac_Pro_v3.4_macOS_Universal.pkg`
- `Pultec-1A_Lilac_Pro_v3.4_macOS_Universal_VST3.zip`

## Si macOS bloquea el archivo por no estar firmado con cuenta de Apple Developer:
Abre **Terminal** y ejecuta:

```bash
xattr -cr "/Library/Audio/Plug-Ins/VST3/Pultec-1A Lilac Pro.vst3"
codesign --force --deep --sign - "/Library/Audio/Plug-Ins/VST3/Pultec-1A Lilac Pro.vst3"
```

Después abre o reescanea plugins en tu DAW.
