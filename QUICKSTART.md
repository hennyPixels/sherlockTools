# Quick Start Guide
## The Chemist's Demise - Interactive Mystery

### Installation

```bash
# Clone or download the repository
cd sherlockTools

# Build the program
make

# Run the mystery
./sherlock_mystery
```

### System Requirements
- **Operating System**: Linux, macOS, or Unix-like system
- **Compiler**: GCC 12.0+ (for C23 support)
- **Memory**: Minimal (< 1 MB)
- **Disk Space**: < 100 KB for executable

### Gameplay Instructions

1. **Start the Program**
   ```bash
   ./sherlock_mystery
   ```

2. **Follow the Story**
   - Read the narrative carefully
   - Press ENTER to advance through scenes
   - Pay attention to Holmes's observations

3. **Learn the Science**
   - Interactive tutorials explain GC-MS
   - Take your time to understand the principles
   - These concepts will help you solve the case

4. **Analyze Evidence**
   When you reach the analysis phase, you'll have three options:

   - **[1] Coffee Flask** - Test for poisons
   - **[2] Lab Coat** - Analyze chemical residues
   - **[3] Fume Hood Air** - Identify vapors
   - **[0] Review Principles** - Refresh your knowledge

5. **Interpret Results**
   After each analysis, you'll see:
   - A total ion chromatogram (TIC) showing when compounds elute
   - Peak identification with retention times
   - Mass spectra showing fragmentation patterns
   - Library match confidence scores

6. **Solve the Mystery**
   - Analyze as much or as little as you want
   - More evidence = better understanding
   - Holmes will make deductions based on your findings

### Tips for Best Experience

**For Learning:**
- Read all educational sections carefully
- Try to predict what compounds might be present
- Compare your predictions to the actual results
- Review the GC-MS principles if confused

**For the Mystery:**
- Analyze all three evidence items for the complete story
- Pay attention to what compounds are present together
- Think about why those specific chemicals would be at a crime scene
- Consider both legal and illegal uses of the compounds

**For Maximum Enjoyment:**
- Use a terminal with at least 80 columns width
- Enable color support for better visuals
- Run in fullscreen for immersive experience
- Take breaks between analyses to absorb the information

### Understanding the Output

#### Chromatogram (Separation Phase)
```
Peak  RT(min)  Height    Area      Compound              Confidence
1     2.45     8500      9054      Chloroform           94.2%
```
- **RT**: How long it took the compound to travel through the column
- **Height**: How much of the compound was detected
- **Confidence**: How certain the identification is (>90% is excellent)

#### Mass Spectrum (Identification Phase)
```
m/z 83: 100.0% (base peak)
m/z 119: 8.0% (molecular ion)
```
- **m/z**: Mass-to-charge ratio of the fragment
- **Base peak**: Most abundant fragment (always 100%)
- **Molecular ion**: The intact molecule before fragmentation

### Troubleshooting

**Problem**: Program won't compile
```bash
# Check GCC version (need 12.0+)
gcc --version

# Try with explicit C23 flag
make clean
gcc -std=c2x -Wall mystery.c gcms.c -lm -o sherlock_mystery
```

**Problem**: Text is garbled or misaligned
- Ensure terminal is at least 80 characters wide
- Use a monospace font
- Try a different terminal emulator

**Problem**: Want to restart the mystery
- Just run `./sherlock_mystery` again
- There's no save system; each run is fresh

### Advanced Usage

#### Rebuild from scratch:
```bash
make clean
make
```

#### Run with debugging:
```bash
gcc -std=c2x -Wall -Wextra -g mystery.c gcms.c -lm -o sherlock_mystery
gdb ./sherlock_mystery
```

#### Check C23 support:
```bash
make test
```

### Educational Use

This program is ideal for:

**Chemistry Classes:**
- Demonstrating chromatography principles
- Teaching mass spectrometry
- Showing real-world applications
- Engaging students with interactive content

**Forensic Science Courses:**
- Illustrating analytical techniques
- Showing evidence processing
- Demonstrating chain of custody
- Teaching result interpretation

**Programming Classes:**
- C23 standard features
- Scientific simulation
- Interactive terminal applications
- Data structure design

### What You'll Learn

By completing this mystery, you will understand:

1. **Gas Chromatography**
   - How compounds separate by boiling point
   - The role of temperature programming
   - What retention time means
   - How carrier gas affects separation

2. **Mass Spectrometry**
   - How molecules are ionized
   - Why fragmentation patterns are unique
   - How m/z ratios identify compounds
   - What library matching involves

3. **Forensic Applications**
   - Arson investigation (accelerant detection)
   - Toxicology (poison identification)
   - Drug analysis (controlled substances)
   - Evidence interpretation

4. **Scientific Method**
   - Hypothesis testing
   - Data interpretation
   - Systematic analysis
   - Drawing conclusions from evidence

### Time Estimate

- **Quick playthrough**: 15-20 minutes
- **Complete analysis**: 30-40 minutes
- **Thorough study**: 45-60 minutes

### After You Finish

Try these challenges:

1. **Replay and choose different analyses**
   - What if you only analyze one sample?
   - Can you solve it without all evidence?

2. **Research the compounds**
   - Look up the compounds in the NIST database
   - Verify the fragmentation patterns are correct
   - Learn about their real-world uses

3. **Explore the code**
   - Read gcms.c to see the simulation details
   - Understand how retention times are calculated
   - See how fragmentation patterns are modeled

4. **Extend the program**
   - Add new compounds to the database
   - Create your own mystery scenario
   - Implement additional forensic tools

### Getting Help

- **Read the full README.md** for detailed information
- **Check the code comments** for implementation details
- **Review the educational sections** within the program
- **Research GC-MS online** for deeper understanding

### Credits

This educational simulation combines:
- Sir Arthur Conan Doyle's Sherlock Holmes
- Modern forensic science techniques
- Real chemical data from NIST
- Interactive storytelling

Created to make analytical chemistry engaging and accessible.

---

**"The world is full of obvious things which nobody by any chance ever observes."**
*- Sherlock Holmes*

Now go forth and solve the mystery! 🔍
