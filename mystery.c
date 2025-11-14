#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include "gcms.h"

// Story state
typedef struct {
    int chapter;
    int suspicion_level;
    bool flask_analyzed;
    bool clothing_analyzed;
    bool air_sample_analyzed;
    bool has_key_evidence;
    char prime_suspect[100];
} StoryState;

void clear_input_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void print_header(const char *title) {
    printf("\n\n");
    printf("╔══════════════════════════════════════════════════════════════════════════╗\n");
    printf("║                                                                          ║\n");
    printf("║  %-70s  ║\n", title);
    printf("║                                                                          ║\n");
    printf("╚══════════════════════════════════════════════════════════════════════════╝\n\n");
}

void print_sherlock_quote(const char *quote) {
    printf("\n┌──────────────────────────────────────────────────────────────────────────┐\n");
    printf("│ Sherlock Holmes:                                                         │\n");
    printf("│ \"%s\"%-*s│\n", quote, (int)(70 - strlen(quote)), "");
    printf("└──────────────────────────────────────────────────────────────────────────┘\n\n");
}

void print_watson_quote(const char *quote) {
    printf("\n┌──────────────────────────────────────────────────────────────────────────┐\n");
    printf("│ Dr. Watson:                                                              │\n");
    printf("│ \"%s\"%-*s│\n", quote, (int)(70 - strlen(quote)), "");
    printf("└──────────────────────────────────────────────────────────────────────────┘\n\n");
}

void chapter1_introduction(StoryState *state) {
    print_header("THE CHEMIST'S DEMISE - Chapter 1: A Call from Scotland Yard");

    printf("The rain pelts against the windows of 221B Baker Street as you sit across\n");
    printf("from Sherlock Holmes. Despite the renovation of the famous address into a\n");
    printf("modern forensic laboratory, Holmes maintains his characteristic armchair\n");
    printf("and the clutter of case files. However, the Victorian gaslight has been\n");
    printf("replaced by the gentle hum of a gas chromatograph-mass spectrometer, its\n");
    printf("LED display glowing softly in the corner.\n\n");

    printf("Holmes is absorbed in calibrating the GC-MS when his phone buzzes.\n\n");

    print_sherlock_quote("Ah, Inspector Lestrade. Still unable to solve crimes without\nmy assistance, I see. Very well, we'll come at once.");

    printf("\nPress ENTER to continue...");
    getchar();

    printf("\nTwenty minutes later, you arrive at a modern pharmaceutical research facility\n");
    printf("in Canary Wharf. Police tape cordons off Laboratory 7, where the body of\n");
    printf("Dr. Marcus Pemberton, a renowned pharmaceutical chemist, was found slumped\n");
    printf("over his workbench this morning.\n\n");

    printf("Inspector Lestrade briefs you:\n\n");

    printf("┌──────────────────────────────────────────────────────────────────────────┐\n");
    printf("│ Inspector Lestrade:                                                      │\n");
    printf("│ \"Dr. Pemberton was working late last night on a confidential drug       │\n");
    printf("│ development project. Security logs show he entered at 8 PM. His         │\n");
    printf("│ assistant found him dead at 7 AM this morning. No signs of forced       │\n");
    printf("│ entry, no obvious wounds. Initial assessment suggests poisoning, but    │\n");
    printf("│ we don't know what killed him.\"                                         │\n");
    printf("└──────────────────────────────────────────────────────────────────────────┘\n\n");

    print_sherlock_quote("Interesting. The absence of evidence is itself evidence.\nWatson, we'll need the GC-MS. This is a chemical problem.");

    printf("\nHolmes surveys the laboratory with his characteristic intensity, his eyes\n");
    printf("moving rapidly across every surface. The lab is state-of-the-art: gleaming\n");
    printf("benches, modern analytical equipment, and secured chemical storage.\n\n");

    printf("The victim's workstation shows:\n");
    printf("  • A half-empty coffee flask on the bench\n");
    printf("  • His white lab coat draped over the chair\n");
    printf("  • An open notebook with chemical formulas\n");
    printf("  • A fume hood left running\n");
    printf("  • His laptop locked but still on\n\n");

    print_sherlock_quote("Three points of interest, Watson. First, observe the coffee\nflask - thermal imaging shows it was poured approximately 9 hours ago.\nSecond, note the creasing pattern on the lab coat. Third, the fume hood\nwas running all night, yet the room has a peculiar odor.");

    printf("\nPress ENTER to continue...");
    getchar();
}

void chapter2_evidence_collection(StoryState *state) {
    print_header("THE CHEMIST'S DEMISE - Chapter 2: Evidence Collection");

    printf("Holmes approaches the scene with latex gloves and a collection kit.\n");
    printf("In the age of modern forensics, his legendary observational skills are\n");
    printf("augmented by the precision of analytical chemistry.\n\n");

    print_sherlock_quote("The game is afoot, Watson. But unlike the Victorian era,\nwe need not rely solely on observation. We can interrogate the molecules\nthemselves. Each substance leaves a chemical fingerprint.");

    printf("\nYou have several items that could be analyzed with the GC-MS:\n\n");

    printf("1. The coffee flask - Could it have been poisoned?\n");
    printf("2. The lab coat - Residues on fabric can tell a story\n");
    printf("3. Air sample from the fume hood - What was being synthesized?\n\n");

    printf("Holmes produces a portable GC-MS unit from his case, a cutting-edge\n");
    printf("instrument that would have seemed like magic in the Victorian era.\n\n");

    print_watson_quote("Holmes, this device... how does it work exactly?");

    print_sherlock_quote("An excellent question, Watson. Before we analyze our evidence,\nallow me to explain the principles. The GC-MS is arguably the most powerful\ntool in forensic chemistry. It combines two analytical techniques into one.");

    printf("\nPress ENTER for GC-MS tutorial...");
    getchar();

    explain_gc_principle();
    explain_ms_principle();
    explain_sample_preparation();

    state->chapter = 2;
}

Sample prepare_coffee_sample(void) {
    printf("\n╔══════════════════════════════════════════════════════════════════════════╗\n");
    printf("║                    EVIDENCE ITEM: COFFEE FLASK                           ║\n");
    printf("╚══════════════════════════════════════════════════════════════════════════╝\n\n");

    printf("Holmes carefully extracts a sample from the coffee flask using a clean\n");
    printf("syringe. The coffee is cold and has a faint chemical odor.\n\n");

    print_sherlock_quote("Observe, Watson. The coffee has separated slightly, suggesting\na non-polar contaminant. We'll use liquid-liquid extraction with hexane\nto isolate any organic compounds.");

    printf("\nExtraction procedure:\n");
    printf("  1. Transfer 5 mL coffee to extraction vial\n");
    printf("  2. Add 5 mL hexane (non-polar solvent)\n");
    printf("  3. Shake vigorously for 2 minutes\n");
    printf("  4. Allow phases to separate\n");
    printf("  5. Collect hexane layer (top) with pipette\n");
    printf("  6. Add 1 µL to GC-MS autosampler vial\n\n");

    printf("Extraction complete. Sample ready for injection.\n");
    printf("\nPress ENTER to begin GC-MS analysis...");
    getchar();

    Sample coffee_sample = create_sample("Coffee flask extract", "Victim's workstation");

    // Coffee spiked with chloroform - classic poisoning agent
    coffee_sample.compound_ids[0] = 0; // Chloroform
    coffee_sample.concentrations[0] = 0.85;

    // Trace amounts from coffee itself
    coffee_sample.compound_ids[1] = 3; // Acetone (trace)
    coffee_sample.concentrations[1] = 0.15;

    coffee_sample.num_compounds = 2;

    return coffee_sample;
}

Sample prepare_clothing_sample(void) {
    printf("\n╔══════════════════════════════════════════════════════════════════════════╗\n");
    printf("║                    EVIDENCE ITEM: LAB COAT                               ║\n");
    printf("╚══════════════════════════════════════════════════════════════════════════╝\n\n");

    printf("Holmes examines the lab coat under UV light, revealing several stains\n");
    printf("invisible to the naked eye.\n\n");

    print_sherlock_quote("Fascinating. Multiple chemical signatures. We'll use SPME\n- Solid Phase Micro Extraction - to capture volatile compounds from\nthe fabric without damaging the evidence.");

    printf("\nSPME procedure:\n");
    printf("  1. Place coat sample in sealed headspace vial\n");
    printf("  2. Heat to 60°C for 15 minutes (releases volatiles)\n");
    printf("  3. Insert SPME fiber into headspace\n");
    printf("  4. Expose fiber for 30 minutes (absorbs volatiles)\n");
    printf("  5. Retract fiber and inject directly into GC inlet\n\n");

    printf("The fiber has absorbed the volatile compounds. Ready for analysis.\n");
    printf("\nPress ENTER to begin GC-MS analysis...");
    getchar();

    Sample clothing_sample = create_sample("Lab coat volatile extraction", "Victim's lab coat");

    // Complex mixture suggesting exposure to accelerants
    clothing_sample.compound_ids[0] = 5; // n-Hexane
    clothing_sample.concentrations[0] = 0.35;

    clothing_sample.compound_ids[1] = 1; // Benzene
    clothing_sample.concentrations[1] = 0.25;

    clothing_sample.compound_ids[2] = 2; // Toluene
    clothing_sample.concentrations[2] = 0.30;

    clothing_sample.compound_ids[3] = 4; // Isooctane
    clothing_sample.concentrations[3] = 0.10;

    clothing_sample.num_compounds = 4;

    return clothing_sample;
}

Sample prepare_air_sample(void) {
    printf("\n╔══════════════════════════════════════════════════════════════════════════╗\n");
    printf("║                    EVIDENCE ITEM: FUME HOOD AIR                         ║\n");
    printf("╚══════════════════════════════════════════════════════════════════════════╝\n\n");

    printf("Holmes uses a gas sampling tube to collect air from the fume hood.\n\n");

    print_sherlock_quote("The fume hood has been running all night, but some residual\nvapors should remain. We'll use thermal desorption to analyze what was\nbeing synthesized when Dr. Pemberton died.");

    printf("\nThermal desorption sampling:\n");
    printf("  1. Draw 1 liter of air through sorbent tube\n");
    printf("  2. Compounds trapped on activated charcoal\n");
    printf("  3. Heat tube to 300°C to release trapped compounds\n");
    printf("  4. Transfer to GC-MS in stream of helium\n\n");

    printf("Air sample captured. Compounds released from sorbent.\n");
    printf("\nPress ENTER to begin GC-MS analysis...");
    getchar();

    Sample air_sample = create_sample("Fume hood air sample", "Laboratory fume hood");

    // Suspicious mixture
    air_sample.compound_ids[0] = 6; // Ethanol
    air_sample.concentrations[0] = 0.20;

    air_sample.compound_ids[1] = 3; // Acetone
    air_sample.concentrations[1] = 0.15;

    air_sample.compound_ids[2] = 7; // Methamphetamine
    air_sample.concentrations[2] = 0.45;

    air_sample.compound_ids[3] = 9; // Nicotine
    air_sample.concentrations[3] = 0.20;

    air_sample.num_compounds = 4;

    return air_sample;
}

void chapter3_analysis_menu(StoryState *state) {
    while (true) {
        print_header("THE CHEMIST'S DEMISE - Chapter 3: Forensic Analysis");

        printf("Holmes stands before the GC-MS, ready to analyze the evidence.\n\n");

        print_sherlock_quote("Elementary, my dear Watson. We must analyze the evidence\nsystematically. Each analysis will take approximately 30 minutes. Choose wisely.");

        printf("\nEvidence available for analysis:\n\n");

        if (!state->flask_analyzed) {
            printf("  [1] Coffee Flask - Could contain poison\n");
        } else {
            printf("  [✓] Coffee Flask - ANALYZED\n");
        }

        if (!state->clothing_analyzed) {
            printf("  [2] Lab Coat - May reveal what victim was working with\n");
        } else {
            printf("  [✓] Lab Coat - ANALYZED\n");
        }

        if (!state->air_sample_analyzed) {
            printf("  [3] Fume Hood Air - What was being synthesized?\n");
        } else {
            printf("  [✓] Fume Hood Air - ANALYZED\n");
        }

        if (state->flask_analyzed || state->clothing_analyzed || state->air_sample_analyzed) {
            printf("  [4] Proceed to deduction\n");
        }

        printf("\n  [0] Review GC-MS principles\n");

        printf("\nYour choice: ");

        int choice;
        if (scanf("%d", &choice) != 1) {
            clear_input_buffer();
            printf("\nInvalid input. Please enter a number.\n");
            printf("Press ENTER to continue...");
            getchar();
            continue;
        }
        clear_input_buffer();

        if (choice == 1 && !state->flask_analyzed) {
            Sample coffee = prepare_coffee_sample();
            AnalysisResult result = perform_gcms_analysis(coffee);
            print_analysis_report(&result);

            printf("\n");
            print_sherlock_quote("Chloroform! A classic poisoning agent. Used in Victorian\ntimes, though modern medicine has replaced it as an anesthetic.\nHighly volatile, sweet-smelling. The victim was poisoned, Watson!");

            state->flask_analyzed = true;
            state->has_key_evidence = true;
            state->suspicion_level += 40;

            printf("\nPress ENTER to continue...");
            getchar();

        } else if (choice == 2 && !state->clothing_analyzed) {
            Sample clothing = prepare_clothing_sample();
            AnalysisResult result = perform_gcms_analysis(clothing);
            print_analysis_report(&result);

            printf("\n");
            print_sherlock_quote("BTEX compounds - benzene, toluene, ethylbenzene, xylene.\nThis is gasoline, Watson! Or more precisely, the aromatic fraction\nof petroleum distillate. Why would a pharmaceutical chemist have\ngasoline residue on his lab coat?");

            state->clothing_analyzed = true;
            state->suspicion_level += 20;

            printf("\nPress ENTER to continue...");
            getchar();

        } else if (choice == 3 && !state->air_sample_analyzed) {
            Sample air = prepare_air_sample();
            AnalysisResult result = perform_gcms_analysis(air);
            print_analysis_report(&result);

            printf("\n");
            print_sherlock_quote("Extraordinary! Methamphetamine synthesis precursors.\nDr. Pemberton wasn't working on legitimate pharmaceuticals last night.\nHe was cooking methamphetamine. The nicotine suggests he was using\nephedrine extracted from tobacco. This explains everything!");

            state->air_sample_analyzed = true;
            state->suspicion_level += 40;

            printf("\nPress ENTER to continue...");
            getchar();

        } else if (choice == 4 && (state->flask_analyzed || state->clothing_analyzed ||
                                   state->air_sample_analyzed)) {
            break;

        } else if (choice == 0) {
            printf("\nWhich aspect would you like to review?\n");
            printf("  [1] Gas Chromatography principles\n");
            printf("  [2] Mass Spectrometry principles\n");
            printf("  [3] Sample preparation\n");
            printf("\nChoice: ");

            int review;
            if (scanf("%d", &review) != 1) {
                clear_input_buffer();
                continue;
            }
            clear_input_buffer();

            switch (review) {
                case 1: explain_gc_principle(); break;
                case 2: explain_ms_principle(); break;
                case 3: explain_sample_preparation(); break;
            }

        } else {
            printf("\nInvalid choice or evidence already analyzed.\n");
            printf("Press ENTER to continue...");
            getchar();
        }
    }

    state->chapter = 3;
}

void chapter4_deduction(StoryState *state) {
    print_header("THE CHEMIST'S DEMISE - Chapter 4: The Deduction");

    printf("Back at 221B Baker Street, Holmes paces before his evidence board,\n");
    printf("connecting the chemical clues with red string in the manner of a\n");
    printf("modern investigator - though his Victorian predecessor would have\n");
    printf("approved of the method.\n\n");

    print_sherlock_quote("Watson, observe the pattern that emerges from our GC-MS data.");

    printf("\nHolmes projects the chromatograms onto a large screen:\n\n");

    if (state->flask_analyzed) {
        printf("COFFEE FLASK:\n");
        printf("  • Chloroform detected at high concentration\n");
        printf("  • Chloroform is volatile, sweet-smelling\n");
        printf("  • Classic poisoning agent from Victorian era\n");
        printf("  • Non-polar, would separate from coffee\n\n");
    }

    if (state->clothing_analyzed) {
        printf("LAB COAT:\n");
        printf("  • BTEX compounds: benzene, toluene, xylene\n");
        printf("  • Plus isooctane and hexane\n");
        printf("  • Characteristic of petroleum distillate/gasoline\n");
        printf("  • Inconsistent with pharmaceutical research\n\n");
    }

    if (state->air_sample_analyzed) {
        printf("FUME HOOD:\n");
        printf("  • Methamphetamine detected\n");
        printf("  • Ephedrine/pseudoephedrine precursors\n");
        printf("  • Nicotine present (tobacco extraction method)\n");
        printf("  • Illegal drug synthesis, not legitimate research\n\n");
    }

    print_sherlock_quote("The chemical evidence tells us a story, Watson.");

    printf("\nHolmes turns to face you:\n\n");

    if (state->air_sample_analyzed) {
        print_sherlock_quote("Dr. Pemberton was not the victim of a simple murder.\nHe was running an illegal methamphetamine laboratory under the guise\nof legitimate pharmaceutical research. Brilliant, really - access to\nprecursor chemicals, laboratory equipment, and cover of night.\n\nThe gasoline residue on his coat? He was likely involved in illicit\nfuel handling - perhaps for destroying evidence or in the extraction\nprocess itself.");

        printf("\nPress ENTER to continue...");
        getchar();

        print_sherlock_quote("But someone knew about his operation. The chloroform in his\ncoffee was deliberate poisoning. Who had access? Who knew about his\nillegal activities? The assistant who found him this morning.");

    } else if (state->flask_analyzed) {
        print_sherlock_quote("We have proof of poisoning - chloroform in the coffee.\nBut without analyzing all evidence, we're missing the full picture.\nThis was not a random murder, Watson. There's a deeper conspiracy.");

    } else {
        print_sherlock_quote("We have some pieces of the puzzle, Watson, but not enough\nfor a complete deduction. The fragmentary evidence suggests criminal\nactivity, but I cannot yet name the murderer with certainty.");
    }

    printf("\nPress ENTER to continue...");
    getchar();
}

void chapter5_conclusion(StoryState *state) {
    print_header("THE CHEMIST'S DEMISE - Chapter 5: Resolution");

    if (state->air_sample_analyzed && state->flask_analyzed) {
        printf("The following morning, Inspector Lestrade arrests Dr. Sarah Chen,\n");
        printf("Pemberton's research assistant and former romantic partner.\n\n");

        printf("In the interrogation room, she confesses:\n\n");

        printf("┌──────────────────────────────────────────────────────────────────────────┐\n");
        printf("│ Dr. Sarah Chen:                                                          │\n");
        printf("│ \"I discovered Marcus was using our lab to manufacture meth. He was      │\n");
        printf("│ going to destroy everything we worked for. Our research, our           │\n");
        printf("│ reputations. When he refused to stop, I... I added chloroform to his   │\n");
        printf("│ coffee. I thought it would just make him unconscious, give me time     │\n");
        printf("│ to report him. I didn't know the dose was lethal.\"                     │\n");
        printf("└──────────────────────────────────────────────────────────────────────────┘\n\n");

        print_sherlock_quote("A tragic case, Watson. Two careers destroyed by greed and\ndesperation. But the GC-MS doesn't lie. The molecules told us the truth\nwhen humans would not. This is the power of modern forensic science.");

        printf("\nInspector Lestrade shakes Holmes's hand:\n\n");

        printf("┌──────────────────────────────────────────────────────────────────────────┐\n");
        printf("│ Inspector Lestrade:                                                      │\n");
        printf("│ \"Without your GC-MS analysis, Holmes, we would never have uncovered    │\n");
        printf("│ the full scope of this case. The chemical evidence was irrefutable.    │\n");
        printf("│ Thank you.\"                                                             │\n");
        printf("└──────────────────────────────────────────────────────────────────────────┘\n\n");

        printf("\n═══════════════════════════════════════════════════════════════════════════\n");
        printf("                              CASE SOLVED                                  \n");
        printf("═══════════════════════════════════════════════════════════════════════════\n\n");

        printf("You successfully identified:\n");
        printf("  ✓ The murder weapon (chloroform)\n");
        printf("  ✓ The victim's illegal activities (meth production)\n");
        printf("  ✓ The murderer's identity (Dr. Chen)\n");
        printf("  ✓ The motive (protecting reputation)\n\n");

        printf("Through the power of Gas Chromatography-Mass Spectrometry, you helped\n");
        printf("Sherlock Holmes solve a complex case that combined poisoning, illegal drug\n");
        printf("manufacturing, and betrayal. The molecular evidence was irrefutable.\n\n");

    } else {
        printf("While you gathered some evidence, the case remains partially unsolved.\n");
        printf("Inspector Lestrade has detained a suspect, but without complete chemical\n");
        printf("analysis, the prosecution's case is weak.\n\n");

        print_sherlock_quote("A partial victory, Watson. We know there was foul play,\nbut without comprehensive GC-MS analysis, we cannot prove the full\nchain of events. In forensic science, thoroughness is everything.");

        printf("\n═══════════════════════════════════════════════════════════════════════════\n");
        printf("                            CASE INCOMPLETE                                \n");
        printf("═══════════════════════════════════════════════════════════════════════════\n\n");

        printf("You may have missed crucial evidence. Consider running a complete analysis\n");
        printf("of all available samples next time.\n\n");
    }

    printf("\n╔══════════════════════════════════════════════════════════════════════════╗\n");
    printf("║                         EDUCATIONAL SUMMARY                              ║\n");
    printf("╚══════════════════════════════════════════════════════════════════════════╝\n\n");

    printf("What you learned about GC-MS:\n\n");

    printf("GAS CHROMATOGRAPHY separates compounds based on:\n");
    printf("  • Boiling point - lighter molecules elute first\n");
    printf("  • Polarity - interaction with column coating\n");
    printf("  • Vapor pressure - governs vaporization\n");
    printf("  • Temperature program - controlled heating releases compounds\n\n");

    printf("MASS SPECTROMETRY identifies compounds by:\n");
    printf("  • Ionization - converting molecules to charged ions\n");
    printf("  • Fragmentation - breaking bonds to create signature patterns\n");
    printf("  • Mass analysis - measuring mass-to-charge ratios\n");
    printf("  • Library matching - comparing to reference databases\n\n");

    printf("FORENSIC APPLICATIONS include:\n");
    printf("  • Arson investigation (accelerant detection)\n");
    printf("  • Drug identification (controlled substances)\n");
    printf("  • Poisoning cases (toxicology screening)\n");
    printf("  • Environmental analysis (pollution, contamination)\n");
    printf("  • Explosives detection (trace analysis)\n\n");

    printf("═══════════════════════════════════════════════════════════════════════════\n\n");

    print_sherlock_quote("Remember, Watson: In the age of analytical chemistry,\nthe truth is written in the molecules themselves. One merely needs\nthe right instruments to read it.");

    printf("\n\n                       THE END\n\n");
    printf("Thank you for experiencing 'The Chemist's Demise' - an interactive mystery\n");
    printf("demonstrating the power of Gas Chromatography-Mass Spectrometry in modern\n");
    printf("forensic investigation.\n\n");
}

int main(void) {
    StoryState state = {
        .chapter = 0,
        .suspicion_level = 0,
        .flask_analyzed = false,
        .clothing_analyzed = false,
        .air_sample_analyzed = false,
        .has_key_evidence = false,
        .prime_suspect = ""
    };

    // Initialize compound database
    init_compound_database();

    // Title screen
    printf("\n\n");
    printf("╔══════════════════════════════════════════════════════════════════════════╗\n");
    printf("║                                                                          ║\n");
    printf("║                        THE CHEMIST'S DEMISE                              ║\n");
    printf("║                                                                          ║\n");
    printf("║               A Sherlock Holmes Interactive Mystery                      ║\n");
    printf("║                                                                          ║\n");
    printf("║                  Featuring Realistic GC-MS Simulation                    ║\n");
    printf("║                                                                          ║\n");
    printf("╔══════════════════════════════════════════════════════════════════════════╗\n\n");

    printf("In this interactive mystery, you will assist the legendary detective\n");
    printf("Sherlock Holmes in solving a murder using cutting-edge forensic science.\n\n");

    printf("You will learn:\n");
    printf("  • How Gas Chromatography separates chemical compounds\n");
    printf("  • How Mass Spectrometry identifies molecules\n");
    printf("  • Real forensic applications of GC-MS technology\n");
    printf("  • How to interpret chromatograms and mass spectra\n\n");

    printf("This simulation uses realistic chemical data and forensic procedures\n");
    printf("based on actual analytical chemistry techniques.\n\n");

    printf("Press ENTER to begin the mystery...");
    getchar();

    // Story chapters
    chapter1_introduction(&state);
    chapter2_evidence_collection(&state);
    chapter3_analysis_menu(&state);
    chapter4_deduction(&state);
    chapter5_conclusion(&state);

    return 0;
}
