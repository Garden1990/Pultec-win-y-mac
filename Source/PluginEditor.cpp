#include "PluginProcessor.h"
#include "PluginEditor.h"

void UnifiedKnobLookAndFeel::drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height,
                                              float sliderPos, const float rotaryStartAngle,
                                              const float rotaryEndAngle, juce::Slider& slider)
{
    auto bounds = juce::Rectangle<float> ((float) x, (float) y, (float) width, (float) height).reduced (5.0f);
    float knobSize = juce::jmin (bounds.getWidth(), bounds.getHeight() - 12.0f);
    float radius = juce::jmax (14.0f, knobSize * 0.44f);
    float cx = bounds.getCentreX();
    float cy = bounds.getY() + radius + 4.0f;
    float toAngle = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);

    auto accent = slider.findColour (juce::Slider::rotarySliderFillColourId);

    for (int ring = 3; ring >= 1; --ring)
    {
        float haloR = radius + (float) ring * 2.4f;
        float alpha = (sliderPos > 0.01f ? 0.14f : 0.06f) / (float) ring;
        g.setColour (accent.withAlpha (alpha));
        g.drawEllipse (cx - haloR, cy - haloR, haloR * 2.0f, haloR * 2.0f, 1.8f);
    }

    juce::Path bgArc;
    bgArc.addCentredArc (cx, cy, radius + 1.5f, radius + 1.5f, 0.0f, rotaryStartAngle, rotaryEndAngle, true);
    g.setColour (juce::Colour (0xff272336));
    g.strokePath (bgArc, juce::PathStrokeType (3.2f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    juce::Path valArc;
    valArc.addCentredArc (cx, cy, radius + 1.5f, radius + 1.5f, 0.0f, rotaryStartAngle, toAngle, true);
    g.setColour (accent.brighter (0.15f));
    g.strokePath (valArc, juce::PathStrokeType (3.8f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    juce::ColourGradient knobGrad (juce::Colour (0xff2e2940), cx, cy - radius,
                                   juce::Colour (0xff14111d), cx, cy + radius, false);
    g.setGradientFill (knobGrad);
    g.fillEllipse (cx - radius, cy - radius, radius * 2.0f, radius * 2.0f);

    g.setColour (accent.withAlpha (0.45f));
    g.drawEllipse (cx - radius, cy - radius, radius * 2.0f, radius * 2.0f, 1.3f);

    float innerR = radius * 0.66f;
    g.setColour (juce::Colour (0xff1c1828));
    g.fillEllipse (cx - innerR, cy - innerR, innerR * 2.0f, innerR * 2.0f);

    juce::Path p;
    p.addRoundedRectangle (-1.6f, -radius + 2.5f, 3.2f, radius * 0.56f, 1.6f);
    p.applyTransform (juce::AffineTransform::rotation (toAngle).translated (cx, cy));
    g.setColour (juce::Colours::white);
    g.fillPath (p);
}

UiThemeColors PultecLilacProAudioProcessorEditor::getThemePalette (int themeIdx) const
{
    switch (themeIdx)
    {
        case 1:
            return {
                juce::Colour (0xff161829), juce::Colour (0xff0e101c),
                juce::Colour (0xff121021), juce::Colour (0xff19162d),
                juce::Colour (0xff1e1b33), juce::Colour (0xff5c7cfa),
                juce::Colour (0xff0d0b17), juce::Colour (0xff2b2645),
                juce::Colour (0xffb197fc), juce::Colour (0xff748ffc),
                juce::Colour (0xff66d9e8), juce::Colour (0xffff8787),
                juce::Colour (0xff63e6be), juce::Colour (0xffffd43b),
                juce::Colour (0xffb197fc), juce::Colour (0xff66d9e8)
            };
        case 2:
            return {
                juce::Colour (0xff1d1726), juce::Colour (0xff120e18),
                juce::Colour (0xff16111e), juce::Colour (0xff1f182b),
                juce::Colour (0xff251d33), juce::Colour (0xffe599f7),
                juce::Colour (0xff110d17), juce::Colour (0xff362a4a),
                juce::Colour (0xffe599f7), juce::Colour (0xff9775fa),
                juce::Colour (0xfff783ac), juce::Colour (0xff66d9e8),
                juce::Colour (0xffffa94d), juce::Colour (0xffffd43b),
                juce::Colour (0xffe599f7), juce::Colour (0xff9775fa)
            };
        case 3:
            return {
                juce::Colour (0xff141624), juce::Colour (0xff0b0d17),
                juce::Colour (0xff0e101c), juce::Colour (0xff151829),
                juce::Colour (0xff1b1f33), juce::Colour (0xff3bc9db),
                juce::Colour (0xff0a0c14), juce::Colour (0xff242b45),
                juce::Colour (0xff9775fa), juce::Colour (0xff748ffc),
                juce::Colour (0xff3bc9db), juce::Colour (0xffda77f2),
                juce::Colour (0xff69db7c), juce::Colour (0xffffd43b),
                juce::Colour (0xff3bc9db), juce::Colour (0xff9775fa)
            };
        default:
            return {
                juce::Colour (0xff1a1626), juce::Colour (0xff110e1a),
                juce::Colour (0xff141020), juce::Colour (0xff1c172c),
                juce::Colour (0xff221c34), juce::Colour (0xff9775fa),
                juce::Colour (0xff0e0b16), juce::Colour (0xff31284a),
                juce::Colour (0xffc084fc), juce::Colour (0xffa855f7),
                juce::Colour (0xff38bdf8), juce::Colour (0xfff472b6),
                juce::Colour (0xff34d399), juce::Colour (0xfffbbf24),
                juce::Colour (0xffc084fc), juce::Colour (0xff38bdf8)
            };
    }
}

void PultecLilacProAudioProcessorEditor::applyTheme (int themeIdx)
{
    int idx = juce::jlimit (0, 3, themeIdx);
    audioProcessor.savedThemeIndex = idx;
    currentTheme = getThemePalette (idx);

    hpfFreqSlider.setColour (juce::Slider::rotarySliderFillColourId, currentTheme.filterAccent);
    lpfFreqSlider.setColour (juce::Slider::rotarySliderFillColourId, currentTheme.filterAccent);
    lowBoostSlider.setColour (juce::Slider::rotarySliderFillColourId, currentTheme.lowAccent);
    lowAttenSlider.setColour (juce::Slider::rotarySliderFillColourId, currentTheme.lowAccent);
    highBoostSlider.setColour (juce::Slider::rotarySliderFillColourId, currentTheme.highAccent);
    highBandwidthSlider.setColour (juce::Slider::rotarySliderFillColourId, currentTheme.highAccent);
    highAttenSlider.setColour (juce::Slider::rotarySliderFillColourId, currentTheme.highAccent);
    meqLowSlider.setColour (juce::Slider::rotarySliderFillColourId, currentTheme.midAccent);
    meqDipSlider.setColour (juce::Slider::rotarySliderFillColourId, currentTheme.midAccent);
    meqHighSlider.setColour (juce::Slider::rotarySliderFillColourId, currentTheme.midAccent);
    inputSlider.setColour (juce::Slider::rotarySliderFillColourId, currentTheme.masterAccent);
    outputSlider.setColour (juce::Slider::rotarySliderFillColourId, currentTheme.masterAccent);
    tubeDriveSlider.setColour (juce::Slider::rotarySliderFillColourId, currentTheme.titleAccent);
    mixSlider.setColour (juce::Slider::rotarySliderFillColourId, currentTheme.highAccent);
    toleranceSlider.setColour (juce::Slider::rotarySliderFillColourId, currentTheme.filterAccent);

    smartAssistBtn.setColour (juce::TextButton::buttonColourId, currentTheme.titleAccent.darker (0.28f));
    infoBadgeLabel.setColour (juce::Label::backgroundColourId, currentTheme.titleAccent.darker (0.18f));
    infoBadgeLabel.setColour (juce::Label::textColourId, juce::Colours::white);
    helpBarLabel.setColour (juce::Label::backgroundColourId, currentTheme.topBar);

    repaint();
}

PultecLilacProAudioProcessorEditor::PultecLilacProAudioProcessorEditor (PultecLilacProAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    boundsConstrainer.setSizeLimits (912, 608, 1710, 1140);
    boundsConstrainer.setFixedAspectRatio (1140.0 / 760.0);
    setResizable (true, true);
    setSize (audioProcessor.savedEditorWidth, audioProcessor.savedEditorHeight);

    resizerCorner = std::make_unique<juce::ResizableCornerComponent> (this, &boundsConstrainer);
    addAndMakeVisible (resizerCorner.get());
    resizerCorner->setAlwaysOnTop (true);

    setWantsKeyboardFocus (true);
    setLookAndFeel (&knobLNF);
    currentTheme = getThemePalette (audioProcessor.savedThemeIndex);

    addAndMakeVisible (bypassBtn);
    bypassAtt = std::make_unique<ButtonAtt> (audioProcessor.apvts, "bypass", bypassBtn);
    registerHelp (&bypassBtn, "BYPASS: Desactiva todo el procesamiento del ecualizador para comparar directamente con la senal original.");

    addAndMakeVisible (presetCategoryBox);
    addAndMakeVisible (presetItemBox);
    addAndMakeVisible (prevPresetBtn);
    addAndMakeVisible (nextPresetBtn);
    addAndMakeVisible (savePresetBtn);
    savePresetBtn.onClick = [this] { promptSaveUserPreset(); };
    prevPresetBtn.onClick = [this]
    {
        int n = presetItemBox.getNumItems();
        if (n > 0)
            presetItemBox.setSelectedItemIndex ((presetItemBox.getSelectedItemIndex() - 1 + n) % n, juce::sendNotification);
    };
    nextPresetBtn.onClick = [this]
    {
        int n = presetItemBox.getNumItems();
        if (n > 0)
            presetItemBox.setSelectedItemIndex ((presetItemBox.getSelectedItemIndex() + 1) % n, juce::sendNotification);
    };
    populatePresetsMenu();
    registerHelp (&presetCategoryBox, "CATEGORIA DE PRESETS: Filtra los 28 ajustes por instrumento (usa la rueda del raton para cambiar rapido).");
    registerHelp (&presetItemBox, "SELECTOR DE PRESET: Carga un ajuste calibrado (puedes recorrerlos con la rueda o flechas < >).");
    registerHelp (&prevPresetBtn, "PRESET ANTERIOR (<): Carga el preset anterior dentro de la categoria activa.");
    registerHelp (&nextPresetBtn, "PRESET SIGUIENTE (>): Carga el siguiente preset dentro de la categoria activa.");
    registerHelp (&savePresetBtn, "GUARDAR PRESET: Guarda tu configuracion actual como un preset propio en Documentos/Lilac Audio.");

    addAndMakeVisible (resetAllBtn);
    resetAllBtn.onClick = [this]
    {
        audioProcessor.resetAllParameters();
        helpBarLabel.setText ("  [INIT] Todos los parametros reiniciados a estado neutro (Ctrl+Z para deshacer).", juce::dontSendNotification);
    };
    registerHelp (&resetAllBtn, "RESET: Devuelve todas las perillas y selectores a cero de un golpe (se guarda en el historial de Ctrl+Z).");

    addAndMakeVisible (slotABtn);
    addAndMakeVisible (slotBBtn);
    addAndMakeVisible (slotCBtn);
    addAndMakeVisible (slotDBtn);
    addAndMakeVisible (copySlotBtn);

    auto selectBank = [this] (int idx)
    {
        audioProcessor.switchToSlot (idx);
        helpBarLabel.setText ("  MEMORIA " + juce::String::charToString ('A' + idx) + " activa para comparacion instantanea.", juce::dontSendNotification);
        repaint();
    };
    slotABtn.onClick = [selectBank] { selectBank (0); };
    slotBBtn.onClick = [selectBank] { selectBank (1); };
    slotCBtn.onClick = [selectBank] { selectBank (2); };
    slotDBtn.onClick = [selectBank] { selectBank (3); };
    copySlotBtn.onClick = [this]
    {
        int active = audioProcessor.getActiveSlot();
        int dest = (active == 0) ? 1 : 0;
        audioProcessor.copyActiveToSlot (dest);
        helpBarLabel.setText ("  COPY: Ajustes de memoria " + juce::String::charToString ('A' + active)
                                  + " copiados a memoria " + juce::String::charToString ('A' + dest) + ".", juce::dontSendNotification);
        repaint();
    };
    registerHelp (&slotABtn, "BANCO A: Activa la memoria A para comparar curvas de EQ al instante.");
    registerHelp (&slotBBtn, "BANCO B: Activa la memoria B para probar alternativas sin perder tu ajuste.");
    registerHelp (&slotCBtn, "BANCO C: Tercera memoria rapida para comparar variantes de mezcla o master.");
    registerHelp (&slotDBtn, "BANCO D: Cuarta memoria rapida para guardar otra alternativa de EQ.");
    registerHelp (&copySlotBtn, "COPY: Copia la memoria activa a la memoria alternativa para hacer variaciones rapidas.");

    addAndMakeVisible (undoBtn);
    addAndMakeVisible (redoBtn);
    undoBtn.onClick = [this]
    {
        audioProcessor.undoManager.undo();
        helpBarLabel.setText ("  DESHACER: Ultimo cambio revertido.", juce::dontSendNotification);
    };
    redoBtn.onClick = [this]
    {
        audioProcessor.undoManager.redo();
        helpBarLabel.setText ("  REHACER: Cambio vuelto a aplicar.", juce::dontSendNotification);
    };
    registerHelp (&undoBtn, "DESHACER (Ctrl+Z): Revierte el ultimo cambio realizado en cualquier perilla o selector.");
    registerHelp (&redoBtn, "REHACER (Ctrl+Y): Vuelve a aplicar un ajuste que acabas de deshacer.");

    addAndMakeVisible (smartTargetBox);
    smartTargetBox.addItemList ({ "Voz", "Bombo/Bajo", "Guitarras", "Mix/Master" }, 1);
    smartTargetBox.setSelectedId (1);
    registerHelp (&smartTargetBox, "TIPO DE PISTA (Smart Assist): Indica que instrumento suena para calibrar el analisis espectral.");

    addAndMakeVisible (smartTimeBox);
    for (int s = 1; s <= 15; ++s)
        smartTimeBox.addItem (juce::String (s) + "s", s);
    smartTimeBox.setSelectedId (3, juce::dontSendNotification);
    registerHelp (&smartTimeBox, "TIEMPO DE ANALISIS (1s - 15s): Elige cuantos segundos escuchara el plugin para estabilizar la autodeteccion.");

    addAndMakeVisible (smartAssistBtn);
    smartAssistBtn.onClick = [this]
    {
        int secs = smartTimeBox.getSelectedId();
        audioProcessor.startSmartAnalysis (smartTargetBox.getSelectedId() - 1, secs > 0 ? secs : 3);
    };
    registerHelp (&smartAssistBtn, "SMART ASSIST v3.4: Analiza el balance real entre graves, medios y agudos (1s-15s) y calibra filtros, Pultec y MEQ-5 conservando el cuerpo.");

    setupCombo (phaseModeBox, { "Fase: Zero Latency", "Fase: Natural (HQ)", "Fase: Lineal (Master)" },
                "MODO DE FASE: Zero Latency (inmediato), Natural Phase (sin deformacion en agudos) o Fase Lineal (cero desfase para buses/master).");
    phaseAtt = std::make_unique<ComboAtt> (audioProcessor.apvts, "phaseMode", phaseModeBox);

    setupCombo (oversamplingBox, { "OS: Off (1x)", "OS: 2x HQ", "OS: 4x Ultra", "OS: 8x Master" },
                "OVERSAMPLING (hasta 8x): Aumenta la resolucion interna para eliminar aliasing en saturacion y agudos extremos.");
    osAtt = std::make_unique<ComboAtt> (audioProcessor.apvts, "oversampling", oversamplingBox);

    setupCombo (stereoModeBox, { "Estereo L/R", "Solo Mid (Centro)", "Solo Side (Lados)", "M/S Split (Graves M / Agudos S)" },
                "ESTEREO / MID-SIDE: Procesa estereo normal, solo centro (Mid), solo lados (Side) o graves en Mid y agudos en Side.");
    stereoAtt = std::make_unique<ComboAtt> (audioProcessor.apvts, "stereoMode", stereoModeBox);

    setupCombo (soloBandBox, { "Escucha: Normal", "Solo: Graves", "Solo: Medios", "Solo: Agudos" },
                "ESCUCHA AISLADA DE BANDA: Permite oir unicamente el efecto aplicado en Graves, Medios o Agudos.");
    soloAtt = std::make_unique<ComboAtt> (audioProcessor.apvts, "soloBand", soloBandBox);

    addAndMakeVisible (showPreSpectrumBtn);
    showPreSpectrumBtn.setToggleState (true, juce::dontSendNotification);
    registerHelp (&showPreSpectrumBtn, "ESPECTRO PRE / POST EQ: Muestra la senal original (gris tenue) superpuesta a la senal procesada.");

    setupCombo (themeBox, { "Tema: Lilac Pro", "Tema: Pultec Blue", "Tema: Warm Plum", "Tema: Midnight Cyan" },
                "TEMA VISUAL (4 COLORES): Cambia el esquema de color unificado de toda la interfaz.");
    themeBox.setSelectedId (audioProcessor.savedThemeIndex + 1, juce::dontSendNotification);
    themeBox.onChange = [this] { applyTheme (themeBox.getSelectedId() - 1); };

    setupKnob (hpfFreqSlider, hpfFreqLabel, "HPF (GRAVE)",
               "FILTRO PASO-ALTO (20 Hz - 350 Hz): Corta subgraves innecesarios antes de entrar a las valvulas (20 Hz = Off).",
               20.0, currentTheme.filterAccent);
    hpfFreqSlider.textFromValueFunction = [] (double val)
    {
        if (val <= 20.5) return juce::String ("OFF");
        return juce::String (juce::roundToInt (val)) + " Hz";
    };
    hpfFreqSlider.valueFromTextFunction = [] (const juce::String& text)
    {
        if (text.trim().equalsIgnoreCase ("OFF")) return 20.0;
        return text.getDoubleValue();
    };
    hpfFreqSlider.updateText();
    hpfFreqAtt = std::make_unique<SliderAtt> (audioProcessor.apvts, "hpfFreqHz", hpfFreqSlider);

    setupCombo (hpfSlopeBox, { "6 dB/oct", "12 dB/oct", "18 dB/oct", "24 dB/oct" },
                "PENDIENTE HPF (6 a 24 dB/oct): 6-12 dB/oct es suave y musical; 18-24 dB/oct limpia de forma quirurgica.");
    hpfSlopeAtt = std::make_unique<ComboAtt> (audioProcessor.apvts, "hpfSlope", hpfSlopeBox);

    setupKnob (lpfFreqSlider, lpfFreqLabel, "LPF (AGUDO)",
               "FILTRO PASO-BAJO (20 kHz - 3 kHz): Suaviza asperezas o brillo excesivo en agudos (20.0 kHz = Off).",
               20000.0, currentTheme.filterAccent);
    lpfFreqSlider.textFromValueFunction = [] (double val)
    {
        if (val >= 19950.0) return juce::String ("OFF");
        if (val >= 1000.0) return juce::String (val / 1000.0, 1) + " kHz";
        return juce::String (juce::roundToInt (val)) + " Hz";
    };
    lpfFreqSlider.valueFromTextFunction = [] (const juce::String& text)
    {
        if (text.trim().equalsIgnoreCase ("OFF")) return 20000.0;
        double v = text.getDoubleValue();
        return text.containsIgnoreCase ("k") ? v * 1000.0 : v;
    };
    lpfFreqSlider.updateText();
    lpfFreqAtt = std::make_unique<SliderAtt> (audioProcessor.apvts, "lpfFreqHz", lpfFreqSlider);

    setupCombo (lpfSlopeBox, { "6 dB/oct", "12 dB/oct", "18 dB/oct", "24 dB/oct" },
                "PENDIENTE LPF (6 a 24 dB/oct): 6-12 dB/oct redondea suavemente; 18-24 dB/oct cierra agudos con firmeza.");
    lpfSlopeAtt = std::make_unique<ComboAtt> (audioProcessor.apvts, "lpfSlope", lpfSlopeBox);

    setupKnob (inputSlider, inputLabel, "ENTRADA", "GANANCIA DE ENTRADA: Controla el nivel antes de las valvulas para excitar mas calor armonico.", 0.0, currentTheme.masterAccent);
    inputAtt = std::make_unique<SliderAtt> (audioProcessor.apvts, "inputGain", inputSlider);

    setupKnob (outputSlider, outputLabel, "SALIDA", "GANANCIA DE SALIDA: Ajusta el volumen final despues de todo el procesamiento.", 0.0, currentTheme.masterAccent);
    outputAtt = std::make_unique<SliderAtt> (audioProcessor.apvts, "outputGain", outputSlider);

    setupCombo (analogModeBox, { "Circuito: Clean Master", "Circuito: Vintage Tube", "Circuito: Hot Iron" },
                "CIRCUITO ANALOGICO: Clean Master (transparente), Vintage Tube (valvula calida) o Hot Iron (saturacion de transformador en graves).");
    analogModeAtt = std::make_unique<ComboAtt> (audioProcessor.apvts, "analogMode", analogModeBox);

    setupKnob (tubeDriveSlider, tubeDriveLabel, "DRIVE", "SATURACION ANALOGICA: Cantidad de color armonico de valvula o nucleo de transformador.", 2.0, currentTheme.titleAccent);
    tubeAtt = std::make_unique<SliderAtt> (audioProcessor.apvts, "tubeDrive", tubeDriveSlider);

    setupKnob (mixSlider, mixLabel, "MEZCLA", "MEZCLA PARALELA (Dry/Wet): Combina la senal original con la procesada (0% seca, 100% procesada).", 100.0, currentTheme.highAccent);
    mixAtt = std::make_unique<SliderAtt> (audioProcessor.apvts, "mix", mixSlider);

    setupKnob (toleranceSlider, toleranceLabel, "TOL L/R", "TOLERANCIA ANALOGICA L/R: Simula micro-diferencias reales entre canal L y R para mayor anchura.", 0.35, currentTheme.filterAccent);
    tolAtt = std::make_unique<SliderAtt> (audioProcessor.apvts, "analogTolerance", toleranceSlider);

    addAndMakeVisible (gainMatchBtn);
    gainMatchAtt = std::make_unique<ButtonAtt> (audioProcessor.apvts, "gainMatch", gainMatchBtn);
    registerHelp (&gainMatchBtn, "AUTO GAIN MATCH: Iguala automaticamente el volumen percibido de salida con el de entrada.");

    addAndMakeVisible (lockOutputBtn);
    registerHelp (&lockOutputBtn, "LOCK (Bloquear Out/Mix): Mantiene fijos Entrada, Salida, Gain Match y Mezcla al cambiar de preset.");

    setupCombo (headroomBox, { "Cal: -18 dBFS", "Cal: -14 dBFS", "Cal: -12 dBFS" },
                "CALIBRACION HEADROOM: Define a que nivel dBFS empieza a saturar con fuerza la etapa analogica.");
    headroomAtt = std::make_unique<ComboAtt> (audioProcessor.apvts, "headroom", headroomBox);

    addAndMakeVisible (lowActiveBtn);
    lowActiveAtt = std::make_unique<ButtonAtt> (audioProcessor.apvts, "lowActive", lowActiveBtn);
    registerHelp (&lowActiveBtn, "ACTIVAR GRAVES EQP-1A: Activa o desactiva independientemente el modulo de graves.");

    setupCombo (lowFreqBox, { "20 Hz", "30 Hz", "60 Hz", "100 Hz" },
                "FRECUENCIA DE GRAVES (CPS): Selecciona la frecuencia grave central para el realce y atenuacion simultanea.");
    lowFreqAtt = std::make_unique<ComboAtt> (audioProcessor.apvts, "lowFreq", lowFreqBox);

    setupKnob (lowBoostSlider, lowBoostLabel, "REALCE GRAVES",
               "REALCE DE GRAVES (Low Boost): Empuja subgraves y cuerpo. Usado junto a Atenuacion crea el 'truco Pultec'.", 0.0, currentTheme.lowAccent);
    lowBoostAtt = std::make_unique<SliderAtt> (audioProcessor.apvts, "lowBoost", lowBoostSlider);

    setupKnob (lowAttenSlider, lowAttenLabel, "ATEN. GRAVES",
               "ATENUACION DE GRAVES (Low Atten): Recorta ligeramente por encima de la frecuencia elegida, limpiando 200-300 Hz.", 0.0, currentTheme.lowAccent);
    lowAttenAtt = std::make_unique<SliderAtt> (audioProcessor.apvts, "lowAtten", lowAttenSlider);

    addAndMakeVisible (highActiveBtn);
    highActiveAtt = std::make_unique<ButtonAtt> (audioProcessor.apvts, "highActive", highActiveBtn);
    registerHelp (&highActiveBtn, "ACTIVAR AGUDOS EQP-1A: Activa o desactiva independientemente el modulo de agudos.");

    setupCombo (highFreqBox, { "3 kHz", "4 kHz", "5 kHz", "8 kHz", "10 kHz", "12 kHz", "16 kHz" },
                "FRECUENCIA REALCE AGUDOS (KCS): Elige la frecuencia de campana ancha para dar brillo o aire sedoso.");
    highFreqAtt = std::make_unique<ComboAtt> (audioProcessor.apvts, "highFreq", highFreqBox);

    setupKnob (highBoostSlider, highBoostLabel, "REALCE AGUDOS",
               "REALCE DE AGUDOS (High Boost): Anade brillo musical y aire sedoso sin sonar metalico ni estridente.", 0.0, currentTheme.highAccent);
    highBoostAtt = std::make_unique<SliderAtt> (audioProcessor.apvts, "highBoost", highBoostSlider);

    setupKnob (highBandwidthSlider, highBandwidthLabel, "ANCHO BANDA",
               "ANCHO DE BANDA (Bandwidth): Controla la amplitud de campana de agudos (Izquierda = mas enfocado, Derecha = muy abierta).", 0.5, currentTheme.highAccent);
    highBwAtt = std::make_unique<SliderAtt> (audioProcessor.apvts, "highBandwidth", highBandwidthSlider);

    setupCombo (highAttenSelBox, { "Aten: 5 kHz", "Aten: 10 kHz", "Aten: 20 kHz" },
                "SELECTOR ATENUACION AGUDOS: Elige el punto de corte del filtro suave de atenuacion en agudos.");
    highAttenSelAtt = std::make_unique<ComboAtt> (audioProcessor.apvts, "highAttenSel", highAttenSelBox);

    setupKnob (highAttenSlider, highAttenLabel, "ATEN. AGUDOS",
               "ATENUACION DE AGUDOS (High Atten): Suaviza agudos asperos o excesivos en el extremo superior.", 0.0, currentTheme.highAccent);
    highAttenAtt = std::make_unique<SliderAtt> (audioProcessor.apvts, "highAtten", highAttenSlider);

    addAndMakeVisible (meqActiveBtn);
    meqActiveAtt = std::make_unique<ButtonAtt> (audioProcessor.apvts, "meqActive", meqActiveBtn);
    registerHelp (&meqActiveBtn, "ACTIVAR MEDIOS MEQ-5: Enciende el modulo clasico de medios Pultec MEQ-5 (dos realces y un recorte central).");

    setupCombo (meqLowFreqBox, { "200 Hz", "300 Hz", "500 Hz", "700 Hz", "1 kHz" },
                "FREC. REALCE MEDIO-GRAVE: Selecciona la frecuencia para dar calidez y cuerpo en medios-graves.");
    meqLowFreqAtt = std::make_unique<ComboAtt> (audioProcessor.apvts, "meqLowPeakFreq", meqLowFreqBox);
    setupKnob (meqLowSlider, meqLowLabel, "MEDIO-GRAVE +",
               "REALCE MEDIO-GRAVE (Low Mid Peak): Da cuerpo y calidez a guitarras, cajas o voces finas.", 0.0, currentTheme.midAccent);
    meqLowAtt = std::make_unique<SliderAtt> (audioProcessor.apvts, "meqLowPeak", meqLowSlider);

    setupCombo (meqDipFreqBox, { "200 Hz", "300 Hz", "500 Hz", "700 Hz", "1 kHz", "1.5 kHz", "2 kHz", "3 kHz", "4 kHz", "5 kHz", "7 kHz" },
                "FREC. RECORTE MEDIOS: Selecciona la frecuencia donde limpiar sonido acartonado, nasal o dureza.");
    meqDipFreqAtt = std::make_unique<ComboAtt> (audioProcessor.apvts, "meqDipFreq", meqDipFreqBox);
    setupKnob (meqDipSlider, meqDipLabel, "RECORTE MEDIOS",
               "RECORTE DE MEDIOS (Mid Dip): Atenua frecuencias molestas o acartonadas en el centro de la mezcla.", 0.0, currentTheme.midAccent);
    meqDipAtt = std::make_unique<SliderAtt> (audioProcessor.apvts, "meqDip", meqDipSlider);

    setupCombo (meqHighFreqBox, { "1.5 kHz", "2 kHz", "3 kHz", "4 kHz", "5 kHz" },
                "FREC. PRESENCIA MEDIO-ALTA: Selecciona la frecuencia para acercar voces, solos o ataque de percusion.");
    meqHighFreqAtt = std::make_unique<ComboAtt> (audioProcessor.apvts, "meqHighPeakFreq", meqHighFreqBox);
    setupKnob (meqHighSlider, meqHighLabel, "MEDIO-ALTO +",
               "REALCE MEDIO-ALTO (High Mid Peak): Anade definicion y presencia frontal en medios-altos.", 0.0, currentTheme.midAccent);
    meqHighAtt = std::make_unique<SliderAtt> (audioProcessor.apvts, "meqHighPeak", meqHighSlider);

    addAndMakeVisible (infoBadgeLabel);
    infoBadgeLabel.setText ("INFO", juce::dontSendNotification);
    infoBadgeLabel.setJustificationType (juce::Justification::centred);
    infoBadgeLabel.setFont (juce::FontOptions (13.0f, juce::Font::bold));

    addAndMakeVisible (helpBarLabel);
    helpBarLabel.setText ("  Pasa el cursor sobre cualquier control (rueda del raton activa). Doble clic Resetea | Shift+arrastrar Ajuste fino.",
                          juce::dontSendNotification);
    helpBarLabel.setColour (juce::Label::textColourId, juce::Colour (0xfff1f5f9));
    helpBarLabel.setFont (juce::FontOptions (14.0f, juce::Font::bold));
    helpBarLabel.setJustificationType (juce::Justification::centredLeft);

    applyTheme (audioProcessor.savedThemeIndex);
    addMouseListener (this, true);
    startTimerHz (25);
}

PultecLilacProAudioProcessorEditor::~PultecLilacProAudioProcessorEditor()
{
    setLookAndFeel (nullptr);
}

bool PultecLilacProAudioProcessorEditor::keyPressed (const juce::KeyPress& key)
{
    if (key == juce::KeyPress ('z', juce::ModifierKeys::ctrlModifier, 0))
    {
        audioProcessor.undoManager.undo();
        helpBarLabel.setText ("  DESHACER (Ctrl+Z): Ultimo cambio deshecho.", juce::dontSendNotification);
        return true;
    }
    if (key == juce::KeyPress ('y', juce::ModifierKeys::ctrlModifier, 0)
        || key == juce::KeyPress ('z', juce::ModifierKeys::ctrlModifier | juce::ModifierKeys::shiftModifier, 0))
    {
        audioProcessor.undoManager.redo();
        helpBarLabel.setText ("  REHACER (Ctrl+Y): Cambio vuelto a aplicar.", juce::dontSendNotification);
        return true;
    }
    return false;
}

void PultecLilacProAudioProcessorEditor::mouseWheelMove (const juce::MouseEvent& event, const juce::MouseWheelDetails& wheel)
{
    if (std::abs (wheel.deltaY) < 0.001f) return;

    auto* comp = event.eventComponent;
    while (comp != nullptr)
    {
        if (auto* combo = dynamic_cast<juce::ComboBox*> (comp))
        {
            int num = combo->getNumItems();
            if (num > 0)
            {
                int cur = combo->getSelectedItemIndex();
                int next = juce::jlimit (0, num - 1, cur + (wheel.deltaY > 0 ? -1 : 1));
                combo->setSelectedItemIndex (next, juce::sendNotification);
                updateHelpBarForComponent (combo);
            }
            return;
        }
        if (auto* slider = dynamic_cast<juce::Slider*> (comp))
        {
            double step = (slider->getMaximum() - slider->getMinimum()) * (event.mods.isShiftDown() ? 0.005 : 0.025);
            double newVal = slider->getValue() + (wheel.deltaY > 0 ? step : -step);
            slider->setValue (juce::jlimit (slider->getMinimum(), slider->getMaximum(), newVal), juce::sendNotification);
            updateHelpBarForComponent (slider);
            return;
        }
        comp = comp->getParentComponent();
    }
}

void PultecLilacProAudioProcessorEditor::mouseDown (const juce::MouseEvent& event)
{
    auto rel = event.getEventRelativeTo (this);
    float sx = (float) getWidth() / 1140.0f;
    float sy = (float) getHeight() / 760.0f;
    juce::Rectangle<int> meterZone (juce::roundToInt (906 * sx), juce::roundToInt (535 * sy),
                                    juce::roundToInt (210 * sx), juce::roundToInt (175 * sy));
    if (meterZone.contains (rel.getPosition()))
    {
        audioProcessor.resetPeakHold();
        helpBarLabel.setText ("  MEDIDORES: Indicadores de pico maximo y saturacion (Clip) reiniciados.", juce::dontSendNotification);
    }
}

void PultecLilacProAudioProcessorEditor::setupKnob (juce::Slider& slider, juce::Label& label, const juce::String& name,
                                                  const juce::String& helpText, double defaultVal, juce::Colour accent)
{
    addAndMakeVisible (slider);
    slider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    slider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 68, 18);
    slider.setDoubleClickReturnValue (true, defaultVal);
    slider.setScrollWheelEnabled (true);
    slider.setColour (juce::Slider::rotarySliderFillColourId, accent);
    slider.setColour (juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
    slider.setColour (juce::Slider::textBoxTextColourId, juce::Colour (0xfff8fafc));
    slider.onValueChange = [this, &slider]
    {
        if (hoveredComponent == &slider)
            updateHelpBarForComponent (&slider);
    };

    addAndMakeVisible (label);
    label.setText (name, juce::dontSendNotification);
    label.setJustificationType (juce::Justification::centred);
    label.setFont (juce::FontOptions (11.0f, juce::Font::bold));
    label.setColour (juce::Label::textColourId, juce::Colour (0xffe2e8f0));

    registerHelp (&slider, helpText);
    registerHelp (&label, helpText);
}

void PultecLilacProAudioProcessorEditor::setupCombo (juce::ComboBox& box, const juce::StringArray& items, const juce::String& helpText)
{
    addAndMakeVisible (box);
    box.addItemList (items, 1);
    box.setSelectedId (1, juce::dontSendNotification);
    registerHelp (&box, helpText);
}

void PultecLilacProAudioProcessorEditor::registerHelp (juce::Component* comp, const juce::String& text)
{
    helpTexts[comp] = text;
}

juce::String PultecLilacProAudioProcessorEditor::getLiveValueReadout (juce::Component* comp) const
{
    if (comp == &hpfFreqSlider || comp == &hpfFreqLabel)
    {
        double v = hpfFreqSlider.getValue();
        return v <= 20.5 ? " [Estado: OFF]" : " [Corte HPF: " + juce::String (juce::roundToInt (v)) + " Hz @ " + hpfSlopeBox.getText() + "]";
    }
    if (comp == &lpfFreqSlider || comp == &lpfFreqLabel)
    {
        double v = lpfFreqSlider.getValue();
        return v >= 19950.0 ? " [Estado: OFF]" : " [Corte LPF: " + juce::String (v / 1000.0, 1) + " kHz @ " + lpfSlopeBox.getText() + "]";
    }
    if (comp == &lowBoostSlider || comp == &lowBoostLabel)
        return " [Valor real: +" + juce::String (lowBoostSlider.getValue() * 1.35, 1) + " dB en " + lowFreqBox.getText() + "]";
    if (comp == &lowAttenSlider || comp == &lowAttenLabel)
        return " [Valor real: -" + juce::String (lowAttenSlider.getValue() * 1.65, 1) + " dB sobre " + lowFreqBox.getText() + "]";
    if (comp == &highBoostSlider || comp == &highBoostLabel)
        return " [Valor real: +" + juce::String (highBoostSlider.getValue() * 1.60, 1) + " dB en " + highFreqBox.getText() + "]";
    if (comp == &highAttenSlider || comp == &highAttenLabel)
        return " [Valor real: -" + juce::String (highAttenSlider.getValue() * 1.50, 1) + " dB (" + highAttenSelBox.getText() + ")]";
    if (comp == &meqLowSlider || comp == &meqLowLabel)
        return " [Valor real: +" + juce::String (meqLowSlider.getValue() * 1.00, 1) + " dB en " + meqLowFreqBox.getText() + "]";
    if (comp == &meqDipSlider || comp == &meqDipLabel)
        return " [Valor real: -" + juce::String (meqDipSlider.getValue() * 1.10, 1) + " dB en " + meqDipFreqBox.getText() + "]";
    if (comp == &meqHighSlider || comp == &meqHighLabel)
        return " [Valor real: +" + juce::String (meqHighSlider.getValue() * 1.00, 1) + " dB en " + meqHighFreqBox.getText() + "]";
    if (comp == &inputSlider || comp == &inputLabel)
        return " [Entrada: " + juce::String (inputSlider.getValue(), 1) + " dB]";
    if (comp == &outputSlider || comp == &outputLabel)
        return " [Salida: " + juce::String (outputSlider.getValue(), 1) + " dB]";
    if (comp == &tubeDriveSlider || comp == &tubeDriveLabel)
        return " [Drive: " + juce::String (tubeDriveSlider.getValue() * 10.0, 0) + "%]";
    if (comp == &mixSlider || comp == &mixLabel)
        return " [Mezcla: " + juce::String (mixSlider.getValue(), 0) + "% Wet]";
    return {};
}

void PultecLilacProAudioProcessorEditor::updateHelpBarForComponent (juce::Component* comp)
{
    auto* cur = comp;
    while (cur != nullptr)
    {
        auto it = helpTexts.find (cur);
        if (it != helpTexts.end())
        {
            hoveredComponent = cur;
            helpBarLabel.setText ("  " + it->second + getLiveValueReadout (cur), juce::dontSendNotification);
            return;
        }
        cur = cur->getParentComponent();
    }
}

void PultecLilacProAudioProcessorEditor::mouseMove (const juce::MouseEvent& event)
{
    updateHelpBarForComponent (event.eventComponent);
}

void PultecLilacProAudioProcessorEditor::mouseEnter (const juce::MouseEvent& event)
{
    updateHelpBarForComponent (event.eventComponent);
}

std::vector<juce::String> PultecLilacProAudioProcessorEditor::getLockedParameterIDs() const
{
    std::vector<juce::String> locks;
    if (lockOutputBtn.getToggleState())
    {
        locks.push_back ("inputGain");
        locks.push_back ("outputGain");
        locks.push_back ("gainMatch");
        locks.push_back ("mix");
    }
    return locks;
}

void PultecLilacProAudioProcessorEditor::promptSaveUserPreset()
{
    auto* dialog = new juce::AlertWindow ("Guardar Preset de Usuario",
                                          "Escribe un nombre para guardar tu ajuste actual en Mis Presets:",
                                          juce::MessageBoxIconType::NoIcon);
    dialog->addTextEditor ("presetName", "Mi Ajuste Pultec", "Nombre:");
    dialog->addButton ("Guardar", 1, juce::KeyPress (juce::KeyPress::returnKey));
    dialog->addButton ("Cancelar", 0, juce::KeyPress (juce::KeyPress::escapeKey));

    dialog->enterModalState (true, juce::ModalCallbackFunction::create ([this, dialog] (int result)
    {
        if (result == 1)
        {
            auto name = dialog->getTextEditorContents ("presetName");
            if (audioProcessor.saveUserPreset (name))
            {
                populatePresetsMenu();
                presetCategoryBox.setText ("Mis Presets", juce::sendNotificationSync);
                presetItemBox.setText (name, juce::dontSendNotification);
                helpBarLabel.setText ("  PRESET GUARDADO: '" + name + "' anadido a la categoria Mis Presets.", juce::dontSendNotification);
            }
        }
        delete dialog;
    }));
}

void PultecLilacProAudioProcessorEditor::populatePresetsMenu()
{
    const auto& all = audioProcessor.getPresets();
    juce::StringArray categories;
    for (const auto& p : all)
        categories.addIfNotAlreadyThere (p.category);
    categories.add ("Mis Presets");

    presetCategoryBox.clear (juce::dontSendNotification);
    presetCategoryBox.addItemList (categories, 1);
    presetCategoryBox.setSelectedId (1, juce::dontSendNotification);

    auto refreshItems = [this]
    {
        presetItemBox.clear (juce::dontSendNotification);
        juce::String selectedCat = presetCategoryBox.getText();

        if (selectedCat == "Mis Presets")
        {
            cachedUserFiles = audioProcessor.getUserPresetFiles();
            for (int i = 0; i < cachedUserFiles.size(); ++i)
                presetItemBox.addItem (cachedUserFiles[i].getFileNameWithoutExtension(), 1000 + i);
        }
        else
        {
            const auto& list = audioProcessor.getPresets();
            for (int i = 0; i < (int) list.size(); ++i)
            {
                if (list[i].category == selectedCat)
                    presetItemBox.addItem (list[i].name, i + 1);
            }
        }

        if (presetItemBox.getNumItems() > 0)
            presetItemBox.setSelectedItemIndex (0, juce::dontSendNotification);
    };

    presetCategoryBox.onChange = refreshItems;
    presetItemBox.onChange = [this]
    {
        int id = presetItemBox.getSelectedId();
        auto locks = getLockedParameterIDs();

        if (id >= 1000)
        {
            int fileIdx = id - 1000;
            if (fileIdx >= 0 && fileIdx < cachedUserFiles.size())
            {
                audioProcessor.loadUserPreset (cachedUserFiles[fileIdx], locks);
                helpBarLabel.setText ("  PRESET DE USUARIO cargado: " + cachedUserFiles[fileIdx].getFileNameWithoutExtension(), juce::dontSendNotification);
            }
        }
        else if (id >= 1)
        {
            int presetIdx = id - 1;
            audioProcessor.loadFactoryPreset (presetIdx, locks);
            const auto& p = audioProcessor.getPresets()[presetIdx];
            helpBarLabel.setText ("  PRESET [" + p.category + " - " + p.name + "]: " + p.description, juce::dontSendNotification);
        }
    };

    refreshItems();
}

void PultecLilacProAudioProcessorEditor::timerCallback()
{
    currentInDb = audioProcessor.getInputLevelDb();
    currentOutDb = audioProcessor.getOutputLevelDb();
    currentInPeakDb = audioProcessor.getInputPeakHoldDb();
    currentOutPeakDb = audioProcessor.getOutputPeakHoldDb();
    currentInLufs = audioProcessor.getInputLoudnessLufs();
    currentOutLufs = audioProcessor.getOutputLoudnessLufs();
    inClipped = audioProcessor.hasInputClipped();
    outClipped = audioProcessor.hasOutputClipped();

    if (audioProcessor.isAnalyzing())
    {
        int pct = (int) (audioProcessor.getAnalysisProgress() * 100.0f);
        smartAssistBtn.setButtonText ("ANALIZANDO " + juce::String (pct) + "%");
    }
    else
    {
        smartAssistBtn.setButtonText ("SMART ASSIST");
    }

    repaint();
}

void PultecLilacProAudioProcessorEditor::paint (juce::Graphics& g)
{
    const float scaleX = (float) getWidth() / 1140.0f;
    const float scaleY = (float) getHeight() / 760.0f;
    juce::Graphics::ScopedSaveState stateGuard (g);
    g.addTransform (juce::AffineTransform::scale (scaleX, scaleY));

    juce::ColourGradient bg (currentTheme.bgTop, 0.0f, 0.0f,
                             currentTheme.bgBottom, 0.0f, 760.0f, false);
    g.setGradientFill (bg);
    g.fillRect (0, 0, 1140, 760);

    g.setColour (currentTheme.topBar);
    g.fillRect (0, 0, 1140, 44);

    g.setColour (currentTheme.titleAccent.darker (0.22f));
    g.fillRoundedRectangle (10.0f, 7.0f, 38.0f, 30.0f, 6.0f);
    g.setColour (juce::Colours::white);
    g.setFont (juce::FontOptions (11.5f, juce::Font::bold));
    g.drawText ("EQ1A", 10, 7, 38, 30, juce::Justification::centred);

    g.setColour (currentTheme.titleAccent);
    g.setFont (juce::FontOptions (15.5f, juce::Font::bold));
    g.drawText ("PULTEC-1A LILAC PRO", 53, 5, 195, 19, juce::Justification::centredLeft);
    g.setColour (juce::Colour (0xff94a3b8));
    g.setFont (juce::FontOptions (10.0f));
    g.drawText ("LILAC AUDIO v3.5", 53, 22, 180, 15, juce::Justification::centredLeft);

    g.setColour (currentTheme.subBar);
    g.fillRect (0, 44, 1140, 38);

    juce::Rectangle<float> curveArea (14.0f, 90.0f, 874.0f, 134.0f);
    g.setColour (currentTheme.screenBg);
    g.fillRoundedRectangle (curveArea, 8.0f);
    g.setColour (currentTheme.panelBorder.withAlpha (0.45f));
    g.drawRoundedRectangle (curveArea, 8.0f, 1.3f);

    const float dbMeterWidth = 54.0f;
    juce::Rectangle<float> plotArea = curveArea.withTrimmedRight (dbMeterWidth);
    juce::Rectangle<float> dbScaleArea (plotArea.getRight(), curveArea.getY(), dbMeterWidth, curveArea.getHeight());

    g.setColour (currentTheme.topBar.withAlpha (0.90f));
    g.fillRoundedRectangle (dbScaleArea.reduced (2.0f, 2.0f), 5.0f);
    g.setColour (currentTheme.gridLine);
    g.drawLine (dbScaleArea.getX(), curveArea.getY() + 4.0f, dbScaleArea.getX(), curveArea.getBottom() - 4.0f, 1.0f);

    const float maxDisplayDb = 18.0f;
    float zeroY = plotArea.getY() + (plotArea.getHeight() - 14.0f) * 0.5f;
    float halfSpanY = (plotArea.getHeight() - 22.0f) * 0.5f;

    auto dbToY = [zeroY, halfSpanY, maxDisplayDb] (float db)
    {
        float clamped = juce::jlimit (-maxDisplayDb, maxDisplayDb, db);
        return zeroY - (clamped / maxDisplayDb) * halfSpanY;
    };

    const float dbTicks[] = { 12.0f, 6.0f, 0.0f, -6.0f, -12.0f };
    const char* dbTickLabels[] = { "+12", "+6", "0 dB", "-6", "-12" };
    g.setFont (juce::FontOptions (9.5f, juce::Font::bold));

    for (int i = 0; i < 5; ++i)
    {
        float ty = dbToY (dbTicks[i]);
        bool isZero = (i == 2);
        g.setColour (isZero ? currentTheme.gridLine.brighter (0.4f) : currentTheme.gridLine);
        g.drawLine (plotArea.getX() + 6.0f, ty, plotArea.getRight() - 4.0f, ty, isZero ? 1.1f : 0.7f);

        g.setColour (isZero ? juce::Colours::white.withAlpha (0.95f) : juce::Colour (0xff94a3b8));
        g.drawText (dbTickLabels[i], (int) dbScaleArea.getX() + 14, (int) ty - 6, 36, 12, juce::Justification::centredLeft);
    }

    const float gridFreqs[] = { 30.0f, 60.0f, 100.0f, 250.0f, 500.0f, 1000.0f, 2500.0f, 5000.0f, 10000.0f, 16000.0f };
    const char* gridLabels[] = { "30", "60", "100", "250", "500", "1k", "2.5k", "5k", "10k", "16k" };
    g.setFont (juce::FontOptions (9.5f));
    for (int i = 0; i < 10; ++i)
    {
        float normX = std::log10 (gridFreqs[i] / 20.0f) / 3.0f;
        float gx = plotArea.getX() + 8.0f + normX * (plotArea.getWidth() - 16.0f);
        g.setColour (currentTheme.gridLine);
        g.drawLine (gx, plotArea.getY() + 4, gx, plotArea.getBottom() - 14, 0.8f);
        g.setColour (juce::Colour (0xff7c87a1));
        g.drawText (gridLabels[i], (int) gx - 16, (int) plotArea.getBottom() - 14, 32, 12, juce::Justification::centred);
    }

    std::array<float, 64> preSpec {}, postSpec {};
    audioProcessor.getSpectrumData (preSpec, postSpec);

    if (showPreSpectrumBtn.getToggleState())
    {
        juce::Path prePath;
        prePath.startNewSubPath (plotArea.getX() + 6, plotArea.getBottom() - 14);
        for (int b = 0; b < 64; ++b)
        {
            float sx = plotArea.getX() + 6.0f + ((float) b / 63.0f) * (plotArea.getWidth() - 12.0f);
            float normDb = juce::jlimit (0.0f, 1.0f, (preSpec[b] + 75.0f) / 75.0f);
            float sy = (plotArea.getBottom() - 14.0f) - normDb * (plotArea.getHeight() - 22.0f);
            prePath.lineTo (sx, sy);
        }
        prePath.lineTo (plotArea.getRight() - 4, plotArea.getBottom() - 14);
        prePath.closeSubPath();
        g.setColour (juce::Colour (0xffe2e8f0).withAlpha (0.09f));
        g.fillPath (prePath);
    }

    juce::Path postPath;
    postPath.startNewSubPath (plotArea.getX() + 6, plotArea.getBottom() - 14);
    for (int b = 0; b < 64; ++b)
    {
        float sx = plotArea.getX() + 6.0f + ((float) b / 63.0f) * (plotArea.getWidth() - 12.0f);
        float normDb = juce::jlimit (0.0f, 1.0f, (postSpec[b] + 75.0f) / 75.0f);
        float sy = (plotArea.getBottom() - 14.0f) - normDb * (plotArea.getHeight() - 22.0f);
        postPath.lineTo (sx, sy);
    }
    postPath.lineTo (plotArea.getRight() - 4, plotArea.getBottom() - 14);
    postPath.closeSubPath();
    g.setColour (currentTheme.postSpecFill.withAlpha (0.18f));
    g.fillPath (postPath);

    std::vector<float> freqs, mags;
    audioProcessor.getMagnitudeResponseCurve (freqs, mags);
    float maxBoostDb = 0.0f;
    float maxCutDb = 0.0f;

    if (! freqs.empty())
    {
        juce::Path eqPath;
        for (size_t i = 0; i < freqs.size(); ++i)
        {
            if (mags[i] > maxBoostDb) maxBoostDb = mags[i];
            if (mags[i] < maxCutDb)   maxCutDb   = mags[i];

            float normX = (float) i / (float) (freqs.size() - 1);
            float px = plotArea.getX() + 6.0f + normX * (plotArea.getWidth() - 12.0f);
            float py = dbToY (mags[i]);
            if (i == 0) eqPath.startNewSubPath (px, py);
            else eqPath.lineTo (px, py);
        }
        g.setColour (currentTheme.curveLine);
        g.strokePath (eqPath, juce::PathStrokeType (2.6f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    }

    float barX = dbScaleArea.getX() + 5.0f;
    float barW = 6.0f;
    float topBarY = dbToY (maxDisplayDb);
    float botBarY = dbToY (-maxDisplayDb);
    g.setColour (juce::Colour (0xff1d182b));
    g.fillRoundedRectangle (barX, topBarY, barW, botBarY - topBarY, 2.5f);

    if (maxBoostDb > 0.1f)
    {
        float yTop = dbToY (maxBoostDb);
        g.setColour (currentTheme.curveLine);
        g.fillRoundedRectangle (barX, yTop, barW, zeroY - yTop, 2.0f);
    }
    if (maxCutDb < -0.1f)
    {
        float yBot = dbToY (maxCutDb);
        g.setColour (currentTheme.highAccent);
        g.fillRoundedRectangle (barX, zeroY, barW, yBot - zeroY, 2.0f);
    }

    g.setFont (juce::FontOptions (8.5f, juce::Font::bold));
    g.setColour (currentTheme.curveLine);
    g.drawText ("+" + juce::String (juce::jmin (18.0f, maxBoostDb), 1),
                (int) dbScaleArea.getX() + 2, (int) curveArea.getY() + 2, (int) dbMeterWidth - 4, 11, juce::Justification::centred);

    g.setColour (currentTheme.highAccent);
    g.drawText (juce::String (juce::jmax (-18.0f, maxCutDb), 1),
                (int) dbScaleArea.getX() + 2, (int) curveArea.getBottom() - 13, (int) dbMeterWidth - 4, 11, juce::Justification::centred);

    auto drawPanel = [&] (juce::Rectangle<int> area, const juce::String& title, juce::Colour accentCol)
    {
        g.setColour (currentTheme.panelBg);
        g.fillRoundedRectangle (area.toFloat(), 9.0f);
        g.setColour (accentCol.withAlpha (0.52f));
        g.drawRoundedRectangle (area.toFloat(), 9.0f, 1.5f);

        g.setColour (accentCol);
        g.setFont (juce::FontOptions (12.0f, juce::Font::bold));
        g.drawText (title, area.getX() + 12, area.getY() + 7, area.getWidth() - 24, 20, juce::Justification::centredLeft);
    };

    drawPanel ({ 14, 234, 212, 244 }, "FILTROS HLF-3C (HP / LP)", currentTheme.filterAccent);
    drawPanel ({ 236, 234, 260, 244 }, "EQP-1A GRAVES (CPS)", currentTheme.lowAccent);
    drawPanel ({ 506, 234, 382, 244 }, "EQP-1A AGUDOS (KCS)", currentTheme.highAccent);
    drawPanel ({ 14, 488, 874, 224 }, "MEQ-5 ECUALIZADOR DE MEDIOS", currentTheme.midAccent);
    drawPanel ({ 900, 90, 226, 622 }, "NIVELES, VALVULAS Y MASTER", currentTheme.masterAccent);

    int activeSlot = audioProcessor.getActiveSlot();
    juce::TextButton* slotBtns[4] = { &slotABtn, &slotBBtn, &slotCBtn, &slotDBtn };
    for (int i = 0; i < 4; ++i)
    {
        slotBtns[i]->setColour (juce::TextButton::buttonColourId,
                                activeSlot == i ? currentTheme.titleAccent : juce::Colour (0xff2a243d));
    }

    auto drawMeter = [&] (int x, int y, int w, int h, float db, float peakDb, bool clipped, const juce::String& tag)
    {
        g.setColour (clipped ? juce::Colours::red : juce::Colour (0xff272138));
        g.fillRoundedRectangle ((float) x, (float) (y - 10), (float) w, 7.0f, 2.0f);

        g.setColour (currentTheme.screenBg);
        g.fillRoundedRectangle ((float) x, (float) y, (float) w, (float) h, 3.0f);

        float norm = juce::jlimit (0.0f, 1.0f, (db + 60.0f) / 60.0f);
        int fillH = (int) (h * norm);
        juce::Colour mCol = (db > -1.0f) ? juce::Colours::red : (db > -12.0f ? currentTheme.masterAccent : currentTheme.filterAccent);
        g.setColour (mCol);
        g.fillRoundedRectangle ((float) x + 2, (float) (y + h - fillH), (float) w - 4, (float) fillH, 2.0f);

        float peakNorm = juce::jlimit (0.0f, 1.0f, (peakDb + 60.0f) / 60.0f);
        int peakY = y + h - (int) (h * peakNorm);
        g.setColour (juce::Colours::white.withAlpha (0.9f));
        g.drawLine ((float) x + 1, (float) peakY, (float) (x + w - 1), (float) peakY, 1.5f);

        g.setColour (juce::Colour (0xffe2e8f0));
        g.setFont (juce::FontOptions (10.5f, juce::Font::bold));
        g.drawText (tag, x - 4, y + h + 2, w + 8, 14, juce::Justification::centred);
    };

    drawMeter (918, 562, 16, 124, currentInDb, currentInPeakDb, inClipped, "IN");
    drawMeter (1090, 562, 16, 124, currentOutDb, currentOutPeakDb, outClipped, "OUT");

    float deltaLufs = currentOutLufs - currentInLufs;
    juce::String inLufsStr  = (currentInLufs < -55.0f)  ? "--.-" : juce::String (currentInLufs, 1);
    juce::String outLufsStr = (currentOutLufs < -55.0f) ? "--.-" : juce::String (currentOutLufs, 1);
    juce::String deltaStr   = (currentInLufs < -55.0f)  ? "0.0"  : ((deltaLufs >= 0.0f ? "+" : "") + juce::String (deltaLufs, 1));

    g.setColour (juce::Colour (0xfff8fafc));
    g.setFont (juce::FontOptions (11.0f, juce::Font::bold));
    g.drawText ("LUFS In:  " + inLufsStr,  940, 558, 144, 16, juce::Justification::centred);
    g.drawText ("LUFS Out: " + outLufsStr, 940, 576, 144, 16, juce::Justification::centred);

    g.setColour (currentTheme.masterAccent);
    g.drawText ("Delta: " + deltaStr + " LU", 940, 595, 144, 16, juce::Justification::centred);

    g.setColour (currentTheme.filterAccent);
    float gmDb = audioProcessor.getGainMatchCompensationDb();
    g.drawText ("Comp GM: " + juce::String (gmDb, 1) + " dB", 940, 616, 144, 16, juce::Justification::centred);

    int lat = audioProcessor.getLatencySamples();
    g.setColour (currentTheme.titleAccent);
    g.setFont (juce::FontOptions (10.5f));
    g.drawText ("Latencia: " + juce::String (lat) + " smp", 940, 635, 144, 16, juce::Justification::centred);

    g.setColour (juce::Colour (0xff94a3b8));
    g.setFont (juce::FontOptions (10.0f));
    g.drawText ("Clic: Reset Picos", 940, 655, 144, 15, juce::Justification::centred);
}

void PultecLilacProAudioProcessorEditor::resized()
{
    const int baseW = 1140;
    const int baseH = 760;
    const float sx = (float) getWidth() / (float) baseW;
    const float sy = (float) getHeight() / (float) baseH;

    audioProcessor.savedEditorWidth = getWidth();
    audioProcessor.savedEditorHeight = getHeight();

    auto setScaledBounds = [sx, sy] (juce::Component& c, int x, int y, int w, int h)
    {
        c.setBounds (juce::roundToInt (x * sx),
                     juce::roundToInt (y * sy),
                     juce::jmax (1, juce::roundToInt (w * sx)),
                     juce::jmax (1, juce::roundToInt (h * sy)));
    };

    setScaledBounds (bypassBtn, 212, 9, 58, 26);
    setScaledBounds (slotABtn, 274, 9, 20, 26);
    setScaledBounds (slotBBtn, 296, 9, 20, 26);
    setScaledBounds (slotCBtn, 318, 9, 20, 26);
    setScaledBounds (slotDBtn, 340, 9, 20, 26);
    setScaledBounds (copySlotBtn, 363, 9, 42, 26);
    setScaledBounds (undoBtn, 409, 9, 25, 26);
    setScaledBounds (redoBtn, 436, 9, 25, 26);
    setScaledBounds (presetCategoryBox, 465, 9, 94, 26);
    setScaledBounds (prevPresetBtn, 562, 9, 20, 26);
    setScaledBounds (presetItemBox, 584, 9, 134, 26);
    setScaledBounds (nextPresetBtn, 720, 9, 20, 26);
    setScaledBounds (savePresetBtn, 744, 9, 52, 26);
    setScaledBounds (resetAllBtn, 799, 9, 42, 26);
    setScaledBounds (smartTargetBox, 845, 9, 88, 26);
    setScaledBounds (smartTimeBox, 936, 9, 50, 26);
    setScaledBounds (smartAssistBtn, 990, 9, 136, 26);

    setScaledBounds (phaseModeBox, 14, 50, 178, 26);
    setScaledBounds (oversamplingBox, 198, 50, 126, 26);
    setScaledBounds (stereoModeBox, 330, 50, 224, 26);
    setScaledBounds (soloBandBox, 560, 50, 168, 26);
    setScaledBounds (showPreSpectrumBtn, 734, 50, 142, 26);
    setScaledBounds (themeBox, 900, 50, 226, 26);

    setScaledBounds (hpfFreqLabel, 20, 264, 96, 16);
    setScaledBounds (hpfFreqSlider, 20, 282, 96, 124);
    setScaledBounds (hpfSlopeBox, 24, 416, 88, 24);

    setScaledBounds (lpfFreqLabel, 124, 264, 96, 16);
    setScaledBounds (lpfFreqSlider, 124, 282, 96, 124);
    setScaledBounds (lpfSlopeBox, 128, 416, 88, 24);

    setScaledBounds (lowActiveBtn, 434, 238, 52, 22);
    setScaledBounds (lowFreqBox, 306, 260, 120, 25);
    setScaledBounds (lowBoostLabel, 248, 290, 114, 17);
    setScaledBounds (lowBoostSlider, 248, 308, 114, 144);
    setScaledBounds (lowAttenLabel, 370, 290, 114, 17);
    setScaledBounds (lowAttenSlider, 370, 308, 114, 144);

    setScaledBounds (highActiveBtn, 826, 238, 52, 22);
    setScaledBounds (highFreqBox, 558, 260, 118, 25);
    setScaledBounds (highAttenSelBox, 760, 260, 116, 25);

    setScaledBounds (highBoostLabel, 514, 290, 118, 17);
    setScaledBounds (highBoostSlider, 514, 308, 118, 144);

    setScaledBounds (highBandwidthLabel, 638, 290, 118, 17);
    setScaledBounds (highBandwidthSlider, 638, 308, 118, 144);

    setScaledBounds (highAttenLabel, 762, 290, 118, 17);
    setScaledBounds (highAttenSlider, 762, 308, 118, 144);

    setScaledBounds (meqActiveBtn, 720, 494, 154, 24);

    setScaledBounds (meqLowFreqBox, 108, 520, 125, 24);
    setScaledBounds (meqLowLabel, 103, 546, 135, 16);
    setScaledBounds (meqLowSlider, 103, 562, 135, 136);

    setScaledBounds (meqDipFreqBox, 388, 520, 125, 24);
    setScaledBounds (meqDipLabel, 383, 546, 135, 16);
    setScaledBounds (meqDipSlider, 383, 562, 135, 136);

    setScaledBounds (meqHighFreqBox, 668, 520, 125, 24);
    setScaledBounds (meqHighLabel, 663, 546, 135, 16);
    setScaledBounds (meqHighSlider, 663, 562, 135, 136);

    setScaledBounds (inputLabel, 914, 116, 92, 16);
    setScaledBounds (inputSlider, 914, 132, 92, 98);

    setScaledBounds (outputLabel, 1020, 116, 92, 16);
    setScaledBounds (outputSlider, 1020, 132, 92, 98);

    setScaledBounds (analogModeBox, 914, 238, 198, 25);

    setScaledBounds (tubeDriveLabel, 914, 272, 92, 16);
    setScaledBounds (tubeDriveSlider, 914, 288, 92, 98);

    setScaledBounds (mixLabel, 1020, 272, 92, 16);
    setScaledBounds (mixSlider, 1020, 288, 92, 98);

    setScaledBounds (toleranceLabel, 914, 398, 92, 16);
    setScaledBounds (toleranceSlider, 914, 414, 92, 96);

    setScaledBounds (gainMatchBtn, 1012, 410, 106, 25);
    setScaledBounds (lockOutputBtn, 1012, 441, 106, 25);
    setScaledBounds (headroomBox, 1012, 472, 106, 26);

    int barH = juce::jmax (30, juce::roundToInt (36 * sy));
    int badgeW = juce::jmax (54, juce::roundToInt (66 * sx));
    infoBadgeLabel.setBounds (juce::roundToInt (10 * sx), getHeight() - barH + juce::roundToInt (5 * sy),
                              badgeW, barH - juce::roundToInt (10 * sy));
    helpBarLabel.setBounds (infoBadgeLabel.getRight() + juce::roundToInt (6 * sx), getHeight() - barH,
                            getWidth() - infoBadgeLabel.getRight() - juce::roundToInt (30 * sx), barH);

    if (resizerCorner != nullptr)
    {
        int cornerSize = juce::jmax (14, juce::roundToInt (18 * juce::jmin (sx, sy)));
        resizerCorner->setBounds (getWidth() - cornerSize, getHeight() - cornerSize, cornerSize, cornerSize);
    }
}
