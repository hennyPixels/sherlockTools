# The Chemist's Demise
## A Sherlock Holmes Interactive Mystery with Realistic GC-MS Simulation

![C23](https://img.shields.io/badge/C-C23-blue.svg)
![License](https://img.shields.io/badge/license-MIT-green.svg)

An interactive mystery novel featuring modern-day Sherlock Holmes using cutting-edge forensic science. This project combines narrative storytelling with highly technical, realistic simulations of Gas Chromatography-Mass Spectrometry (GC-MS) - one of the most powerful analytical tools in forensic chemistry.

## Overview

In this interactive experience, you'll:
- Solve a murder mystery alongside Sherlock Holmes
- Learn how Gas Chromatography-Mass Spectrometry works
- Analyze real forensic evidence using simulated GC-MS equipment
- Understand the science behind modern forensic investigations
- See how chemistry reveals truth at the molecular level

## Features

### Realistic GC-MS Simulation
- **Gas Chromatography**: Accurate simulation of compound separation based on:
  - Boiling points and vapor pressure
  - Kovats retention indices
  - Temperature programming (ramping)
  - Carrier gas flow dynamics
  - Column characteristics

- **Mass Spectrometry**: Detailed ionization and fragmentation modeling:
  - Electron impact ionization (70 eV)
  - Realistic fragmentation patterns
  - Mass-to-charge ratio (m/z) analysis
  - Isotope peak simulation
  - Spectral library matching with confidence scores

### Educational Content
- Step-by-step explanations of forensic procedures
- Layperson-friendly descriptions of complex chemistry
- Interactive learning through gameplay
- Real-world forensic applications
- Visual chromatograms and mass spectra

### Interactive Storytelling
- Multiple evidence items to analyze
- Player choice in investigation approach
- Different outcomes based on thoroughness
- Atmospheric Victorian-meets-modern aesthetic
- Classic Holmes deduction combined with modern science

## The Science

### Gas Chromatography (GC)
Gas chromatography separates volatile compounds in a mixture by:
1. **Vaporization**: Sample is injected into a heated inlet (250-300°C)
2. **Carrier Gas**: Helium flows through the column at constant rate (~1 mL/min)
3. **Column Separation**: 30-meter capillary column with stationary phase coating
4. **Temperature Program**: Oven temperature ramps to elute compounds progressively
5. **Detection**: Each compound exits at characteristic retention time

### Mass Spectrometry (MS)
Mass spectrometry identifies compounds by:
1. **Ionization**: Electron impact creates molecular ions (M⁺•)
2. **Fragmentation**: Molecular ions break at weak bonds
3. **Mass Analysis**: Fragments separated by mass-to-charge ratio (m/z)
4. **Detection**: Intensity measured for each m/z value
5. **Library Matching**: Spectrum compared to reference database

### Forensic Applications
The simulation includes realistic forensically-relevant compounds:
- **Accelerants**: Benzene, toluene, gasoline components (arson investigation)
- **Poisons**: Chloroform, nicotine (toxicology)
- **Drugs**: Methamphetamine, cocaine (narcotics identification)
- **Solvents**: Acetone, ethanol, hexane (trace evidence)

## Technical Implementation

### C23 Features Used
This project showcases modern C23 standard features:
- `nullptr` keyword instead of NULL macro
- `<stdbool.h>` native boolean support
- Improved type safety and initialization
- Modern standard library features

### Code Structure
```
sherlockTools/
├── gcms.h          # GC-MS data structures and function declarations
├── gcms.c          # GC-MS simulation implementation
├── mystery.c       # Interactive story and main program
├── Makefile        # Build configuration
└── README.md       # This file
```

### Key Components

**Compound Database** (`gcms.c:init_compound_database`)
- 10 forensically relevant compounds
- Real molecular weights and formulas
- Accurate boiling points and retention indices
- Authentic fragmentation patterns from NIST database

**Chromatographic Simulation** (`gcms.c:separate_compounds`)
- Retention time calculation based on thermodynamics
- Gaussian peak shape modeling
- Peak width and area integration
- Temperature program effects

**Mass Spectral Simulation** (`gcms.c:ionize_and_analyze`)
- Electron impact fragmentation
- Isotope peak generation (chlorine compounds)
- Relative intensity calculations
- Total ion current tracking

**Library Matching** (`gcms.c:match_spectrum_to_library`)
- Spectral comparison algorithms
- Confidence score calculation
- Quality assessment

## Building and Running

### Requirements
- **GCC 12.0+** (for C23 support) or compatible compiler
- Standard C library with math support (`-lm`)
- Linux/Unix/macOS environment (tested on Linux)

### Quick Start
```bash
# Build the project
make

# Run the mystery
./sherlock_mystery

# Or build and run in one command
make run
```

### Build Options
```bash
make          # Build executable
make run      # Build and run
make clean    # Remove build files
make test     # Check compiler and C23 support
make help     # Show help message
```

## How to Play

1. **Start the Program**: Run `./sherlock_mystery`
2. **Read the Introduction**: Follow the narrative to the crime scene
3. **Learn the Science**: Interactive tutorials explain GC-MS principles
4. **Collect Evidence**: Choose which samples to analyze
5. **Run Analyses**: Watch realistic GC-MS simulations
6. **Interpret Results**: Study chromatograms and mass spectra
7. **Make Deductions**: Use chemical evidence to solve the case

### Tips for Best Experience
- Analyze all three evidence items for the complete story
- Take time to read the educational explanations
- Pay attention to the mass spectra - they're key evidence
- Think like both a detective and a chemist

## Educational Value

This simulation is designed for:
- **Chemistry Students**: Learn GC-MS in an engaging context
- **Forensic Science Enthusiasts**: See real analytical techniques
- **Mystery Fans**: Solve crimes with science
- **Programmers**: Study C23 and scientific simulation code

### Learning Objectives
After completing this experience, users will understand:
- Basic principles of chromatography
- How mass spectrometry identifies molecules
- Forensic applications of analytical chemistry
- Sample preparation and extraction techniques
- Interpretation of analytical data
- The power of instrumental analysis in investigations

## The Story

**Setting**: Modern-day London

**Characters**:
- Sherlock Holmes (equipped with 21st-century forensic tools)
- Dr. Watson (narrator and assistant)
- Inspector Lestrade (Scotland Yard)
- Dr. Marcus Pemberton (victim - pharmaceutical chemist)
- Dr. Sarah Chen (suspect - research assistant)

**Plot**: A prominent chemist is found dead in his laboratory. No obvious cause of death, no signs of struggle. Holmes must use GC-MS analysis to uncover what happened by examining chemical evidence: a coffee flask, a lab coat, and air samples from the crime scene.

## Technical Accuracy

### Validated Against Real Data
- Molecular weights from IUPAC standards
- Boiling points from CRC Handbook
- Fragmentation patterns from NIST Mass Spectral Library
- Retention indices from published literature
- Forensic procedures from FBI Chemistry Unit protocols

### Simplifications for Gameplay
While highly realistic, some aspects are simplified:
- Real GC-MS analysis takes 20-45 minutes; simulated instantly
- Actual library search scans 300,000+ spectra; simulated
- Real quantification requires calibration curves; estimated
- Professional interpretation needs extensive training; guided

## Code Quality

### Standards Compliance
- Full C23 standard compliance
- Wall -Wextra pedantic warnings enabled
- Clean compilation with no warnings
- Memory-safe design (no dynamic allocation in critical paths)

### Best Practices
- Modular design with clear separation of concerns
- Comprehensive comments explaining complex algorithms
- Const-correctness for data integrity
- Defensive programming with bounds checking

## Future Enhancements

Potential additions for future versions:
- Additional forensic tools (FTIR, XRF, DNA analysis)
- More complex mysteries with multiple cases
- Quantitative analysis and calibration curves
- 2D gas chromatography (GCxGC) simulation
- Tandem mass spectrometry (MS/MS)
- Real-time plotting with graphical output
- Save/load game state
- Multiple difficulty levels

## Acknowledgments

### Scientific References
- NIST Chemistry WebBook for spectral data
- CRC Handbook of Chemistry and Physics
- "Mass Spectrometry: Principles and Applications" by E. de Hoffmann
- FBI Laboratory Handbook of Forensic Services

### Inspiration
- Sir Arthur Conan Doyle's original Sherlock Holmes stories
- Modern forensic science textbooks
- Real cases solved using GC-MS analysis

## License

This project is released under the MIT License. See LICENSE file for details.

## Author

Created as a demonstration of:
- Modern C programming (C23 standard)
- Scientific simulation techniques
- Educational software design
- Interactive storytelling with technical content

## Contributing

Suggestions for improvements are welcome:
- Additional forensic compounds and scenarios
- Enhanced visualization techniques
- More detailed chemical explanations
- Bug fixes and optimizations

## Contact

For questions about the science, code, or educational use, please open an issue on the repository.

---

**"When you have eliminated the impossible, whatever remains, however improbable, must be the truth... and the molecules never lie."**
*- Sherlock Holmes (with a modern twist)*

## Appendix: Understanding the Output

### Chromatogram Interpretation
```
Peak  RT(min)  Height    Area      Compound              Confidence
1     2.45     8500      9054      Chloroform           94.2%
```
- **RT (Retention Time)**: When compound exits the column
- **Height**: Peak intensity (arbitrary units)
- **Area**: Integrated peak area (proportional to concentration)
- **Confidence**: Library match quality (>90% = excellent)

### Mass Spectrum Features
```
m/z 83: 100.0% (base peak)
m/z 85: 64.0% (isotope peak)
m/z 119: 8.0% (molecular ion)
```
- **m/z**: Mass-to-charge ratio
- **Base peak**: Most abundant fragment (100%)
- **Molecular ion (M⁺)**: Intact ionized molecule
- **Isotope peaks**: Heavy isotope contributions (e.g., Cl-37)

### Sample Preparation Methods
- **Liquid-Liquid Extraction**: Separates compounds by polarity
- **SPME**: Solid Phase Micro Extraction for volatiles
- **Thermal Desorption**: Releases trapped compounds from sorbents
- **Headspace**: Analyzes vapors above sample

---

**Happy investigating! The game is afoot!** 🔍
