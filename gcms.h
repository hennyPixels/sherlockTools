#ifndef GCMS_H
#define GCMS_H

#include <stdint.h>
#include <stdbool.h>

// C23 features: using nullptr, true/false from stdbool.h

// Physical constants and typical GC-MS parameters
#define MAX_COMPOUNDS 50
#define MAX_FRAGMENTS 100
#define MAX_PEAKS 200
#define SPECTRUM_SIZE 500
#define TEMPERATURE_MIN 50.0   // °C
#define TEMPERATURE_MAX 350.0  // °C
#define FLOW_RATE 1.0          // mL/min (helium carrier gas)
#define IONIZATION_ENERGY 70.0 // eV (electron impact)
#define COLUMN_LENGTH 30.0     // meters
#define COLUMN_DIAMETER 0.25   // mm

// Compound database structure
typedef struct {
    char name[100];
    char formula[50];
    double molecular_weight;
    double boiling_point;      // °C
    double retention_index;    // Kovats retention index
    double vapor_pressure;     // kPa at 25°C
    int num_fragments;
    struct {
        int mz;                // mass-to-charge ratio
        double intensity;      // relative intensity (0-100)
    } fragments[MAX_FRAGMENTS];
} Compound;

// GC chromatogram peak
typedef struct {
    double retention_time;     // minutes
    double peak_height;        // arbitrary units
    double peak_area;          // integrated area
    double peak_width;         // minutes (at half height)
    int compound_id;           // reference to compound database
} ChromatographicPeak;

// Mass spectrum
typedef struct {
    int mz_values[SPECTRUM_SIZE];
    double intensities[SPECTRUM_SIZE];
    int num_points;
    double total_ion_current;
} MassSpectrum;

// GC oven parameters
typedef struct {
    double initial_temp;       // °C
    double initial_time;       // minutes
    double ramp_rate;          // °C/min
    double final_temp;         // °C
    double final_time;         // minutes
} TemperatureProgram;

// GC-MS instrument state
typedef struct {
    TemperatureProgram temp_program;
    double carrier_flow;       // mL/min
    double column_pressure;    // kPa
    double current_temp;       // °C
    double current_time;       // minutes
    bool detector_on;
    bool ms_scanning;
    ChromatographicPeak peaks[MAX_PEAKS];
    int num_peaks;
} GCMS_Instrument;

// Sample being analyzed
typedef struct {
    char description[200];
    int compound_ids[MAX_COMPOUNDS];
    double concentrations[MAX_COMPOUNDS]; // relative amounts
    int num_compounds;
    char source[100];
} Sample;

// Analysis result
typedef struct {
    Sample sample;
    ChromatographicPeak peaks[MAX_PEAKS];
    int num_peaks;
    MassSpectrum spectra[MAX_PEAKS];
    double confidence_scores[MAX_PEAKS]; // 0-100%
    char interpretation[1000];
} AnalysisResult;

// Function declarations
void init_compound_database(void);
void init_gcms_instrument(GCMS_Instrument *gcms);
void explain_gc_principle(void);
void explain_ms_principle(void);
void explain_sample_preparation(void);

Sample create_sample(const char *description, const char *source);
void inject_sample(GCMS_Instrument *gcms, Sample *sample);
void run_temperature_program(GCMS_Instrument *gcms, Sample *sample);
void separate_compounds(GCMS_Instrument *gcms, Sample *sample);
MassSpectrum ionize_and_analyze(const Compound *compound, double concentration);
void match_spectrum_to_library(MassSpectrum *spectrum, int *compound_id, double *confidence);

AnalysisResult perform_gcms_analysis(Sample sample);
void print_analysis_report(const AnalysisResult *result);
void print_chromatogram(const AnalysisResult *result);
void print_mass_spectrum(const MassSpectrum *spectrum, int peak_num);

// Compound database access
const Compound* get_compound(int id);
int get_num_compounds(void);

#endif // GCMS_H
