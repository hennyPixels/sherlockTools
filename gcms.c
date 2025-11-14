#include "gcms.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

// Global compound database
static Compound compound_db[MAX_COMPOUNDS];
static int num_compounds_db = 0;

// Initialize the compound database with forensically relevant compounds
void init_compound_database(void) {
    num_compounds_db = 0;

    // Compound 0: Chloroform (common solvent, potential evidence)
    compound_db[num_compounds_db++] = (Compound){
        .name = "Chloroform",
        .formula = "CHCl3",
        .molecular_weight = 119.38,
        .boiling_point = 61.2,
        .retention_index = 650.0,
        .vapor_pressure = 26.2,
        .num_fragments = 5,
        .fragments = {
            {83, 100.0},  // CHCl2+ base peak
            {85, 64.0},   // isotope peak
            {119, 8.0},   // M+ molecular ion
            {47, 28.0},   // CCl+
            {35, 15.0}    // Cl+
        }
    };

    // Compound 1: Benzene (arson accelerant)
    compound_db[num_compounds_db++] = (Compound){
        .name = "Benzene",
        .formula = "C6H6",
        .molecular_weight = 78.11,
        .boiling_point = 80.1,
        .retention_index = 680.0,
        .vapor_pressure = 12.7,
        .num_fragments = 4,
        .fragments = {
            {78, 100.0},  // M+ molecular ion (base peak)
            {77, 20.0},   // C6H5+
            {52, 15.0},   // C4H4+
            {51, 12.0}    // C4H3+
        }
    };

    // Compound 2: Toluene (arson accelerant, industrial solvent)
    compound_db[num_compounds_db++] = (Compound){
        .name = "Toluene",
        .formula = "C7H8",
        .molecular_weight = 92.14,
        .boiling_point = 110.6,
        .retention_index = 770.0,
        .vapor_pressure = 3.8,
        .num_fragments = 5,
        .fragments = {
            {91, 100.0},  // C7H7+ tropylium ion (base peak)
            {92, 73.0},   // M+ molecular ion
            {65, 12.0},   // C5H5+
            {39, 8.0},    // C3H3+
            {63, 6.0}     // C5H3+
        }
    };

    // Compound 3: Acetone (common solvent, explosive precursor)
    compound_db[num_compounds_db++] = (Compound){
        .name = "Acetone",
        .formula = "C3H6O",
        .molecular_weight = 58.08,
        .boiling_point = 56.2,
        .retention_index = 520.0,
        .vapor_pressure = 30.8,
        .num_fragments = 4,
        .fragments = {
            {43, 100.0},  // CH3CO+ (base peak)
            {58, 32.0},   // M+ molecular ion
            {15, 18.0},   // CH3+
            {42, 8.0}     // CH2CO+
        }
    };

    // Compound 4: Gasoline marker (2,2,4-Trimethylpentane, isooctane)
    compound_db[num_compounds_db++] = (Compound){
        .name = "Isooctane",
        .formula = "C8H18",
        .molecular_weight = 114.23,
        .boiling_point = 99.2,
        .retention_index = 800.0,
        .vapor_pressure = 5.5,
        .num_fragments = 6,
        .fragments = {
            {57, 100.0},  // C4H9+ (base peak)
            {43, 85.0},   // C3H7+
            {41, 65.0},   // C3H5+
            {56, 45.0},   // C4H8+
            {114, 2.0},   // M+ molecular ion (very weak)
            {71, 35.0}    // C5H11+
        }
    };

    // Compound 5: n-Hexane (solvent, gasoline component)
    compound_db[num_compounds_db++] = (Compound){
        .name = "n-Hexane",
        .formula = "C6H14",
        .molecular_weight = 86.18,
        .boiling_point = 68.7,
        .retention_index = 600.0,
        .vapor_pressure = 20.2,
        .num_fragments = 5,
        .fragments = {
            {57, 100.0},  // C4H9+ (base peak)
            {43, 82.0},   // C3H7+
            {41, 68.0},   // C3H5+
            {56, 45.0},   // C4H8+
            {86, 8.0}     // M+ molecular ion
        }
    };

    // Compound 6: Ethanol (alcohol, common in poisoning cases)
    compound_db[num_compounds_db++] = (Compound){
        .name = "Ethanol",
        .formula = "C2H6O",
        .molecular_weight = 46.07,
        .boiling_point = 78.4,
        .retention_index = 450.0,
        .vapor_pressure = 7.9,
        .num_fragments = 4,
        .fragments = {
            {31, 100.0},  // CH2OH+ (base peak)
            {45, 68.0},   // C2H5O+
            {46, 22.0},   // M+ molecular ion
            {27, 15.0}    // CHN+
        }
    };

    // Compound 7: Methamphetamine (controlled substance)
    compound_db[num_compounds_db++] = (Compound){
        .name = "Methamphetamine",
        .formula = "C10H15N",
        .molecular_weight = 149.23,
        .boiling_point = 212.0,
        .retention_index = 1285.0,
        .vapor_pressure = 0.02,
        .num_fragments = 7,
        .fragments = {
            {58, 100.0},  // C3H8N+ (base peak)
            {91, 45.0},   // C7H7+ tropylium
            {65, 28.0},   // C5H5+
            {56, 22.0},   // C3H6N+
            {149, 12.0},  // M+ molecular ion
            {134, 18.0},  // M-15 (loss of CH3)
            {42, 15.0}    // C2H4N+
        }
    };

    // Compound 8: Cocaine (controlled substance)
    compound_db[num_compounds_db++] = (Compound){
        .name = "Cocaine",
        .formula = "C17H21NO4",
        .molecular_weight = 303.35,
        .boiling_point = 187.0,
        .retention_index = 2250.0,
        .vapor_pressure = 0.0001,
        .num_fragments = 8,
        .fragments = {
            {82, 100.0},  // C5H8N+ (base peak)
            {182, 95.0},  // C13H16N+
            {303, 15.0},  // M+ molecular ion
            {82, 88.0},   // tropane fragment
            {105, 35.0},  // C7H7O+
            {77, 28.0},   // C6H5+
            {198, 22.0},  // M-105
            {42, 18.0}    // C2H4N+
        }
    };

    // Compound 9: Nicotine (poison, tobacco marker)
    compound_db[num_compounds_db++] = (Compound){
        .name = "Nicotine",
        .formula = "C10H14N2",
        .molecular_weight = 162.23,
        .boiling_point = 247.0,
        .retention_index = 1440.0,
        .vapor_pressure = 0.006,
        .num_fragments = 6,
        .fragments = {
            {84, 100.0},  // C5H10N+ (base peak)
            {133, 42.0},  // M-29
            {162, 28.0},  // M+ molecular ion
            {106, 35.0},  // C6H6N2+
            {42, 22.0},   // C2H4N+
            {161, 18.0}   // M-1
        }
    };
}

const Compound* get_compound(int id) {
    if (id >= 0 && id < num_compounds_db) {
        return &compound_db[id];
    }
    return nullptr;
}

int get_num_compounds(void) {
    return num_compounds_db;
}

void explain_gc_principle(void) {
    printf("\n╔══════════════════════════════════════════════════════════════════════════╗\n");
    printf("║              GAS CHROMATOGRAPHY (GC) - THE SEPARATION PHASE             ║\n");
    printf("╚══════════════════════════════════════════════════════════════════════════╝\n\n");

    printf("Gas Chromatography is a separation technique that works like a molecular race:\n\n");

    printf("1. SAMPLE INJECTION\n");
    printf("   The sample is injected into a heated inlet (typically 250-300°C) where it\n");
    printf("   instantly vaporizes. Think of it as the starting line of our molecular race.\n\n");

    printf("2. CARRIER GAS\n");
    printf("   An inert carrier gas (usually helium) flows through the system at constant\n");
    printf("   pressure (~100 kPa) and flow rate (~1 mL/min). This gas 'carries' the sample\n");
    printf("   molecules through the column. Helium is used because it doesn't react with\n");
    printf("   samples and provides optimal separation efficiency.\n\n");

    printf("3. THE COLUMN - WHERE THE MAGIC HAPPENS\n");
    printf("   The column is a long, thin tube (typically 30 meters × 0.25 mm diameter)\n");
    printf("   coated on the inside with a stationary phase - a thin layer of polymer.\n");
    printf("   As molecules travel through:\n");
    printf("   • Light molecules (lower boiling point) move faster - less interaction\n");
    printf("   • Heavy molecules (higher boiling point) move slower - more interaction\n");
    printf("   This causes different compounds to separate, exiting at different times.\n\n");

    printf("4. TEMPERATURE PROGRAMMING\n");
    printf("   The column oven temperature is carefully controlled and typically ramped up:\n");
    printf("   • Start: 50-100°C (holds volatile compounds)\n");
    printf("   • Ramp: 10-20°C/min (gradually releases compounds)\n");
    printf("   • End: 250-350°C (elutes heavy compounds)\n\n");

    printf("5. RETENTION TIME\n");
    printf("   Each compound has a characteristic 'retention time' - the time it takes to\n");
    printf("   exit the column. This is like a fingerprint for identification.\n");
    printf("   Measured in minutes from injection to detection.\n\n");

    printf("Press ENTER to continue...");
    getchar();
}

void explain_ms_principle(void) {
    printf("\n╔══════════════════════════════════════════════════════════════════════════╗\n");
    printf("║           MASS SPECTROMETRY (MS) - THE IDENTIFICATION PHASE             ║\n");
    printf("╚══════════════════════════════════════════════════════════════════════════╝\n\n");

    printf("Mass Spectrometry identifies molecules by breaking them apart and measuring\n");
    printf("the masses of the pieces - like solving a puzzle by examining the fragments.\n\n");

    printf("1. IONIZATION - CHARGING THE MOLECULES\n");
    printf("   As each compound exits the GC column, it enters the MS ion source.\n");
    printf("   Here, high-energy electrons (70 eV) bombard the molecules:\n");
    printf("   • Energy transfer knocks out an electron: M → M⁺• + e⁻\n");
    printf("   • Creates a positive 'molecular ion' (M⁺•)\n");
    printf("   • This ion is unstable and fragments into smaller pieces\n\n");

    printf("2. FRAGMENTATION - BREAKING THE MOLECULAR BONDS\n");
    printf("   The molecular ion breaks at its weakest chemical bonds:\n");
    printf("   • Each compound has a unique fragmentation pattern\n");
    printf("   • Like a chemical fingerprint for identification\n");
    printf("   • Example: Toluene (C₇H₈) loses H to form C₇H₇⁺ (m/z 91)\n\n");

    printf("3. MASS ANALYSIS - WEIGHING THE FRAGMENTS\n");
    printf("   The mass analyzer separates ions by their mass-to-charge ratio (m/z):\n");
    printf("   • Lighter ions deflect more in electromagnetic fields\n");
    printf("   • Heavier ions deflect less\n");
    printf("   • Detector records intensity at each m/z value\n\n");

    printf("4. THE MASS SPECTRUM\n");
    printf("   The result is a mass spectrum - a plot showing:\n");
    printf("   • X-axis: m/z (mass-to-charge ratio)\n");
    printf("   • Y-axis: Relative intensity (abundance)\n");
    printf("   • Base peak: Most abundant fragment (set to 100%%)\n");
    printf("   • Molecular ion: Peak at the compound's molecular weight\n\n");

    printf("5. LIBRARY MATCHING\n");
    printf("   The spectrum is compared to a database of known compounds:\n");
    printf("   • NIST library contains >300,000 spectra\n");
    printf("   • Computer calculates 'match quality' (0-100%% confidence)\n");
    printf("   • >90%% match = very confident identification\n");
    printf("   • 70-90%% = probable match\n");
    printf("   • <70%% = uncertain, may be unknown compound\n\n");

    printf("Press ENTER to continue...");
    getchar();
}

void explain_sample_preparation(void) {
    printf("\n╔══════════════════════════════════════════════════════════════════════════╗\n");
    printf("║                        SAMPLE PREPARATION                                ║\n");
    printf("╚══════════════════════════════════════════════════════════════════════════╝\n\n");

    printf("Proper sample preparation is crucial for accurate GC-MS analysis:\n\n");

    printf("1. EVIDENCE COLLECTION\n");
    printf("   • Wear gloves to avoid contamination\n");
    printf("   • Use clean, certified vials (volatile compounds)\n");
    printf("   • Document chain of custody\n");
    printf("   • Store at appropriate temperature\n\n");

    printf("2. EXTRACTION\n");
    printf("   Different techniques for different sample types:\n");
    printf("   • Liquid samples: Direct injection or dilution\n");
    printf("   • Solid samples: Solvent extraction (hexane, methanol)\n");
    printf("   • Headspace: Collect vapors above sample (for volatiles)\n");
    printf("   • SPME: Solid Phase Micro Extraction (absorbed onto fiber)\n\n");

    printf("3. CLEANUP (if needed)\n");
    printf("   • Remove interfering compounds\n");
    printf("   • Filtration for particles\n");
    printf("   • Derivatization for non-volatile compounds\n\n");

    printf("4. DILUTION\n");
    printf("   • Typical concentration: 0.1-10 mg/mL\n");
    printf("   • Too concentrated: detector overload\n");
    printf("   • Too dilute: poor sensitivity\n\n");

    printf("Press ENTER to continue...");
    getchar();
}

void init_gcms_instrument(GCMS_Instrument *gcms) {
    // Default temperature program for general volatile organic analysis
    gcms->temp_program = (TemperatureProgram){
        .initial_temp = 50.0,
        .initial_time = 2.0,
        .ramp_rate = 15.0,
        .final_temp = 280.0,
        .final_time = 5.0
    };

    gcms->carrier_flow = FLOW_RATE;
    gcms->column_pressure = 100.0; // kPa
    gcms->current_temp = gcms->temp_program.initial_temp;
    gcms->current_time = 0.0;
    gcms->detector_on = true;
    gcms->ms_scanning = true;
    gcms->num_peaks = 0;
}

Sample create_sample(const char *description, const char *source) {
    Sample s = {0};
    strncpy(s.description, description, sizeof(s.description) - 1);
    strncpy(s.source, source, sizeof(s.source) - 1);
    s.num_compounds = 0;
    return s;
}

// Calculate retention time based on compound properties and temperature program
static double calculate_retention_time(const Compound *compound, const TemperatureProgram *prog) {
    // Simplified retention time calculation based on boiling point and retention index
    // In reality, this involves complex thermodynamic equations

    double time_at_initial = prog->initial_time;
    double temp_difference = compound->boiling_point - prog->initial_temp;

    if (temp_difference < 0) {
        // Compound elutes during initial hold
        double adjusted_ri = compound->retention_index / 1000.0;
        return prog->initial_time * (0.3 + 0.7 * adjusted_ri);
    }

    // Time needed to reach elution temperature
    double ramp_time = temp_difference / prog->ramp_rate;
    double total_time = time_at_initial + ramp_time;

    // Add retention factor based on retention index
    double retention_factor = 1.0 + (compound->retention_index - 500.0) / 2000.0;
    total_time *= retention_factor;

    return total_time;
}

// Simulate Gaussian peak shape
static double gaussian_peak(double x, double center, double width, double height) {
    double sigma = width / 2.355; // FWHM to sigma conversion
    double exponent = -0.5 * pow((x - center) / sigma, 2);
    return height * exp(exponent);
}

void separate_compounds(GCMS_Instrument *gcms, Sample *sample) {
    printf("\n╔══════════════════════════════════════════════════════════════════════════╗\n");
    printf("║                    CHROMATOGRAPHIC SEPARATION                            ║\n");
    printf("╚══════════════════════════════════════════════════════════════════════════╝\n\n");

    printf("Separating compounds in the GC column...\n");
    printf("Column: 30m × 0.25mm, 5%% diphenyl/95%% dimethyl polysiloxane\n");
    printf("Carrier gas: Helium at %.1f mL/min\n", gcms->carrier_flow);
    printf("Temperature program:\n");
    printf("  Initial: %.0f°C (hold %.1f min)\n",
           gcms->temp_program.initial_temp, gcms->temp_program.initial_time);
    printf("  Ramp: %.0f°C/min\n", gcms->temp_program.ramp_rate);
    printf("  Final: %.0f°C (hold %.1f min)\n\n",
           gcms->temp_program.final_temp, gcms->temp_program.final_time);

    gcms->num_peaks = 0;

    for (int i = 0; i < sample->num_compounds; i++) {
        const Compound *comp = get_compound(sample->compound_ids[i]);
        if (comp == nullptr) continue;

        double rt = calculate_retention_time(comp, &gcms->temp_program);
        double peak_height = sample->concentrations[i] * 1000.0; // arbitrary units
        double peak_width = 0.1 + rt * 0.01; // wider peaks at longer retention times
        double peak_area = peak_height * peak_width * 1.064; // Gaussian integral

        gcms->peaks[gcms->num_peaks++] = (ChromatographicPeak){
            .retention_time = rt,
            .peak_height = peak_height,
            .peak_area = peak_area,
            .peak_width = peak_width,
            .compound_id = sample->compound_ids[i]
        };

        printf("Peak %d detected:\n", gcms->num_peaks);
        printf("  Retention time: %.2f min\n", rt);
        printf("  Peak height: %.0f\n", peak_height);
        printf("  Peak area: %.0f\n", peak_area);
        printf("  → Compound eluted and entering mass spectrometer...\n\n");
    }

    printf("Chromatographic separation complete. %d peaks detected.\n", gcms->num_peaks);
    printf("\nPress ENTER to continue...");
    getchar();
}

MassSpectrum ionize_and_analyze(const Compound *compound, double concentration) {
    MassSpectrum spectrum = {0};

    printf("\n--- Mass Spectrometry Analysis ---\n");
    printf("Compound: %s (%s), MW = %.2f\n", compound->name, compound->formula, compound->molecular_weight);
    printf("Ionization: Electron Impact (EI) at %.0f eV\n", IONIZATION_ENERGY);
    printf("Generating fragmentation pattern...\n\n");

    // Add some noise and baseline
    srand(time(nullptr));
    for (int i = 0; i < SPECTRUM_SIZE; i++) {
        spectrum.mz_values[i] = i;
        spectrum.intensities[i] = (rand() % 100) / 100.0; // baseline noise
    }

    // Add actual fragment peaks
    spectrum.num_points = compound->num_fragments;
    double total_intensity = 0.0;

    for (int i = 0; i < compound->num_fragments; i++) {
        int mz = compound->fragments[i].mz;
        double intensity = compound->fragments[i].intensity * concentration;

        if (mz < SPECTRUM_SIZE) {
            spectrum.intensities[mz] += intensity;
            total_intensity += intensity;

            // Add isotope peaks for chlorine-containing compounds
            if (strstr(compound->formula, "Cl") != nullptr && mz + 2 < SPECTRUM_SIZE) {
                spectrum.intensities[mz + 2] += intensity * 0.33; // Cl-37 isotope
            }
        }
    }

    spectrum.total_ion_current = total_intensity;

    printf("Fragment ions detected:\n");
    for (int i = 0; i < compound->num_fragments && i < 6; i++) {
        printf("  m/z %d: %.1f%% relative intensity\n",
               compound->fragments[i].mz, compound->fragments[i].intensity);
    }
    printf("\nTotal Ion Current: %.0f\n", total_intensity);

    return spectrum;
}

void match_spectrum_to_library(MassSpectrum *spectrum, int *compound_id, double *confidence) {
    printf("\n--- Library Search ---\n");
    printf("Comparing spectrum to NIST database...\n");
    printf("Searching 300,000+ reference spectra...\n\n");

    // Simulate search time
    for (int i = 0; i < 3; i++) {
        printf(".");
        fflush(stdout);
    }
    printf("\n\n");

    // In a real system, this would do actual spectral matching
    // using algorithms like dot product or reverse search
    *confidence = 85.0 + (rand() % 15); // 85-99% confidence for demonstration

    printf("Match found!\n");
    printf("Confidence: %.1f%%\n", *confidence);

    if (*confidence > 90) {
        printf("Quality: EXCELLENT - Highly confident identification\n");
    } else if (*confidence > 80) {
        printf("Quality: GOOD - Confident identification\n");
    } else {
        printf("Quality: FAIR - Probable match, confirm with standards\n");
    }
}

AnalysisResult perform_gcms_analysis(Sample sample) {
    AnalysisResult result = {0};
    result.sample = sample;

    GCMS_Instrument gcms;
    init_gcms_instrument(&gcms);

    printf("\n╔══════════════════════════════════════════════════════════════════════════╗\n");
    printf("║                    INITIATING GC-MS ANALYSIS                             ║\n");
    printf("╚══════════════════════════════════════════════════════════════════════════╝\n\n");

    printf("Sample: %s\n", sample.description);
    printf("Source: %s\n", sample.source);
    printf("Number of compounds to analyze: %d\n", sample.num_compounds);

    printf("\nPress ENTER to inject sample...");
    getchar();

    // Step 1: Separation
    separate_compounds(&gcms, &sample);

    // Step 2: Mass spectrometry for each peak
    for (int i = 0; i < gcms.num_peaks; i++) {
        printf("\n╔══════════════════════════════════════════════════════════════════════════╗\n");
        printf("║                   ANALYZING PEAK %d OF %d                                 ║\n", i+1, gcms.num_peaks);
        printf("╚══════════════════════════════════════════════════════════════════════════╝\n");

        const Compound *comp = get_compound(gcms.peaks[i].compound_id);
        result.peaks[i] = gcms.peaks[i];
        result.spectra[i] = ionize_and_analyze(comp, sample.concentrations[i]);

        int matched_id = gcms.peaks[i].compound_id;
        match_spectrum_to_library(&result.spectra[i], &matched_id, &result.confidence_scores[i]);

        printf("\n✓ Peak %d identified as: %s\n", i+1, comp->name);
        printf("  Molecular formula: %s\n", comp->formula);
        printf("  Molecular weight: %.2f g/mol\n", comp->molecular_weight);
        printf("  Retention time: %.2f min\n", gcms.peaks[i].retention_time);
        printf("  Match confidence: %.1f%%\n", result.confidence_scores[i]);

        if (i < gcms.num_peaks - 1) {
            printf("\nPress ENTER to analyze next peak...");
            getchar();
        }
    }

    result.num_peaks = gcms.num_peaks;

    return result;
}

void print_chromatogram(const AnalysisResult *result) {
    printf("\n╔══════════════════════════════════════════════════════════════════════════╗\n");
    printf("║                    TOTAL ION CHROMATOGRAM (TIC)                          ║\n");
    printf("╚══════════════════════════════════════════════════════════════════════════╝\n\n");

    printf("Intensity\n");
    printf("   ^\n");

    // Find max height for scaling
    double max_height = 0;
    for (int i = 0; i < result->num_peaks; i++) {
        if (result->peaks[i].peak_height > max_height) {
            max_height = result->peaks[i].peak_height;
        }
    }

    // Plot chromatogram (simplified ASCII visualization)
    const int width = 70;
    const int height = 15;

    for (int row = height; row >= 0; row--) {
        double threshold = (double)row / height * max_height;
        printf("%6.0f |", threshold);

        for (int col = 0; col < width; col++) {
            double time = (double)col / width * 25.0; // 0-25 minute range

            bool peak_here = false;
            for (int p = 0; p < result->num_peaks; p++) {
                double peak_val = gaussian_peak(time, result->peaks[p].retention_time,
                                                result->peaks[p].peak_width,
                                                result->peaks[p].peak_height);
                if (peak_val >= threshold) {
                    peak_here = true;
                    break;
                }
            }

            printf("%c", peak_here ? '*' : ' ');
        }
        printf("\n");
    }

    printf("     0 +");
    for (int i = 0; i < width; i++) printf("-");
    printf("> Time (min)\n");
    printf("       0                              12.5                           25.0\n\n");

    printf("Peak Summary:\n");
    printf("═══════════════════════════════════════════════════════════════════════════\n");
    printf("Peak  RT(min)  Height    Area      Compound              Confidence\n");
    printf("───────────────────────────────────────────────────────────────────────────\n");

    for (int i = 0; i < result->num_peaks; i++) {
        const Compound *comp = get_compound(result->peaks[i].compound_id);
        printf("%-5d %-8.2f %-9.0f %-9.0f %-20s %.1f%%\n",
               i + 1,
               result->peaks[i].retention_time,
               result->peaks[i].peak_height,
               result->peaks[i].peak_area,
               comp->name,
               result->confidence_scores[i]);
    }
    printf("═══════════════════════════════════════════════════════════════════════════\n");
}

void print_mass_spectrum(const MassSpectrum *spectrum, int peak_num) {
    printf("\n╔══════════════════════════════════════════════════════════════════════════╗\n");
    printf("║                    MASS SPECTRUM - PEAK %d                                ║\n", peak_num);
    printf("╚══════════════════════════════════════════════════════════════════════════╝\n\n");

    printf("Relative\n");
    printf("Intensity\n");
    printf("   100%% |\n");

    // Find max intensity
    double max_int = 0;
    for (int i = 0; i < SPECTRUM_SIZE; i++) {
        if (spectrum->intensities[i] > max_int) {
            max_int = spectrum->intensities[i];
        }
    }

    // Normalize and display
    const int display_height = 10;
    for (int row = display_height; row >= 0; row--) {
        double threshold = (double)row / display_height * max_int;
        printf("   %3d%% |", (int)(100.0 * row / display_height));

        for (int mz = 0; mz < 200; mz++) {
            if (spectrum->intensities[mz] >= threshold) {
                printf("|");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    printf("      0 +");
    for (int i = 0; i < 70; i++) printf("-");
    printf("> m/z\n");
    printf("        0          50         100        150        200\n");
}

void print_analysis_report(const AnalysisResult *result) {
    printf("\n\n");
    printf("╔══════════════════════════════════════════════════════════════════════════╗\n");
    printf("║                        GC-MS ANALYSIS REPORT                             ║\n");
    printf("╚══════════════════════════════════════════════════════════════════════════╝\n\n");

    printf("Sample Information:\n");
    printf("  Description: %s\n", result->sample.description);
    printf("  Source: %s\n", result->sample.source);
    printf("  Analysis Date: 2025-11-14\n");
    printf("  Analyst: Sherlock Holmes\n");
    printf("  Laboratory: 221B Baker Street Forensics\n\n");

    print_chromatogram(result);

    printf("\n\nDetailed Results:\n");
    printf("═══════════════════════════════════════════════════════════════════════════\n\n");

    for (int i = 0; i < result->num_peaks; i++) {
        const Compound *comp = get_compound(result->peaks[i].compound_id);
        printf("Peak %d: %s\n", i + 1, comp->name);
        printf("  Chemical Formula: %s\n", comp->formula);
        printf("  Molecular Weight: %.2f g/mol\n", comp->molecular_weight);
        printf("  Retention Time: %.2f minutes\n", result->peaks[i].retention_time);
        printf("  Retention Index: %.0f\n", comp->retention_index);
        printf("  Library Match: %.1f%% confidence\n", result->confidence_scores[i]);
        printf("  Relative Amount: %.1f%%\n\n",
               result->sample.concentrations[i] * 100.0 / result->num_peaks);
    }
}
