# SpectralTilt

<div align="center">
  <img src="spectral_tilt_screenshot.png" alt="Spectral Tilt Screenshot"/>
</div>
<br>
<p>


**SpectralTilt** is a lightweight and intuitive JUCE-based audio plugin (VST/AU) that applies a spectral tilt to audio signals. It allows you to boost or cut low and high frequencies simultaneously using a simple rotary control, giving your mix quick tonal shaping without using a full EQ.

---

## Features

- **Single rotary control** to adjust tilt from -24 dB to +24 dB  
- **Low-shelf and high-shelf filtering** for intuitive tonal control  
- **Lightweight and CPU-friendly**  
- **Supports stereo channels**  
- **VST3 / AU compatible** (via JUCE)

---

## Installation

1. Open `SpectralTilt.jucer` in **Projucer**.  
2. Save and export for your target IDE (Visual Studio, Xcode, etc.).  
3. Build the plugin in your IDE.  
4. Load the resulting VST/AU in your DAW of choice.

---

## Usage

- **Positive tilt**: boosts highs, cuts lows.  
- **Negative tilt**: boosts lows, cuts highs.  
- The **tilt knob** displays the current dB value below it.

---

## License

This project is licensed under the MIT License — see [LICENSE](LICENSE.txt) for details.

---

## Contributions

Contributions are welcome! Fork the repository and submit pull requests with improvements or new features.
