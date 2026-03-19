/*
 * A Rapid Introduction to Molecular Biology
 *
 * Figure 1. A 1900 drawing by Edmund Wilson of onion cells at different stages of mitosis.
 * The sample has been dyed, causing chromatin in the cells (which soaks up the dye) to appear
 * in greater contrast to the rest of the cell.
 *
 * Figure 2. A sketch of DNA's primary structure.
 *
 * Making up all living material, the cell is considered to be the building block of life. The
 * nucleus, a component of most eukaryotic cells, was identified as the hub of cellular activity
 * 150 years ago. Viewed under a light microscope, the nucleus appears only as a darker region
 * of the cell, but as we increase magnification, we find that the nucleus is densely filled with
 * a stew of macromolecules called chromatin. During mitosis (eukaryotic cell division), most of
 * the chromatin condenses into long, thin strings called chromosomes. See Figure 1 for a figure
 * of cells in different stages of mitosis.
 *
 * One class of the macromolecules contained in chromatin are called nucleic acids. Early 20th
 * century research into the chemical identity of nucleic acids culminated with the conclusion
 * that nucleic acids are polymers, or repeating chains of smaller, similarly structured
 * molecules known as monomers. Because of their tendency to be long and thin, nucleic acid
 * polymers are commonly called strands.
 *
 * The nucleic acid monomer is called a nucleotide and is used as a unit of strand length
 * (abbreviated to nt). Each nucleotide is formed of three parts: a sugar molecule, a
 * negatively charged ion called a phosphate, and a compound called a nucleobase ("base"
 * for short). Polymerization is achieved as the sugar of one nucleotide bonds to the
 * phosphate of the next nucleotide in the chain, which forms a sugar-phosphate backbone
 * for the nucleic acid strand. A key point is that the nucleotides of a specific type of
 * nucleic acid always contain the same sugar and phosphate molecules, and they differ only
 * in their choice of base. Thus, one strand of a nucleic acid can be differentiated from
 * another based solely on the order of its bases; this ordering of bases defines a
 * nucleic acid's primary structure.
 *
 * For example, Figure 2 shows a strand of deoxyribose nucleic acid (DNA), in which the
 * sugar is called deoxyribose, and the only four choices for nucleobases are molecules
 * called adenine (A), cytosine (C), guanine (G), and thymine (T).
 *
 * Problem
 *
 * A string is simply an ordered collection of symbols selected from some alphabet and formed
 * into a word; the length of a string is the number of symbols that it contains.
 *
 * An example of a length 21 DNA string (whose alphabet contains the symbols 'A', 'C', 'G',
 * and 'T') is "ATGCTTCAGAAAGGTCTTACG".
 *
 * Given: A DNA string s of length at most 1000 nt.
 *
 * Return: Four integers (separated by spaces) counting the respective number of times that
 * the symbols 'A', 'C', 'G', and 'T' occur in s.
 */

#include <stdio.h>    // for printf, fprintf, fopen, fgets, fgetc, perror
#include <stdlib.h>   // for exit, malloc, free
#include <string.h>   // for strcmp

#define MAX_LEN 2000  // allow some buffer beyond 1000

// Prints usage instructions to stderr
void print_usage(const char *prog_name) {
    fprintf(stderr,
            "Usage: %s [-f <file_path>] [-s \"<DNA_string>\"]\n"
            "  -f <file_path>   Read DNA string from a file (one line, max 1000 nt).\n"
            "  -s \"<DNA>\"      Supply the DNA string directly on the command line.\n"
            "  (If neither -f nor -s is given, you'll be prompted to enter it manually.)\n",
            prog_name);
}

// Count nucleotides in the given C-string and print counts
void count_and_print(const char *dna) {
    int countA = 0, countC = 0, countG = 0, countT = 0;
    const char *p = dna;  // pointer for walking through the string

    // Loop over each character until end-of-string
    while (*p != '\0') {
        switch (*p) {
            case 'A': countA++; break;
            case 'C': countC++; break;
            case 'G': countG++; break;
            case 'T': countT++; break;
            // ignore any other characters (spaces, newlines, lowercase, etc.)
        }
        p++;
    }

    // Output counts in the required order
    printf("%d %d %d %d\n", countA, countC, countG, countT);
}

int main(int argc, char *argv[]) {
    char *dna = NULL;           // will point to our DNA string buffer
    FILE *fp = NULL;            // file pointer if reading from file
    int i;

    // Check command-line flags
    for (i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-f") == 0) {
            // File-input mode
            if (i + 1 >= argc) {
                fprintf(stderr, "Error: -f requires a file path argument\n");
                print_usage(argv[0]);
                exit(EXIT_FAILURE);
            }
            fp = fopen(argv[++i], "r");
            if (!fp) {
                perror("Error opening file");
                exit(EXIT_FAILURE);
            }
            // Allocate buffer and read one line
            dna = malloc(MAX_LEN);
            if (!fgets(dna, MAX_LEN, fp)) {
                perror("Error reading from file");
                exit(EXIT_FAILURE);
            }
            fclose(fp);
            count_and_print(dna);
            free(dna);
            return 0;

        } else if (strcmp(argv[i], "-s") == 0) {
            // Direct-string mode
            if (i + 1 >= argc) {
                fprintf(stderr, "Error: -s requires a DNA string argument\n");
                print_usage(argv[0]);
                exit(EXIT_FAILURE);
            }
            dna = argv[++i];  // point dna to the provided string
            count_and_print(dna);
            return 0;

        } else {
            // Unknown flag
            fprintf(stderr, "Unknown option: %s\n", argv[i]);
            print_usage(argv[0]);
            exit(EXIT_FAILURE);
        }
    }

    // If we reach here, no -f or -s was provided: interactive mode
    dna = malloc(MAX_LEN);
    if (!dna) {
        perror("Allocation error");
        exit(EXIT_FAILURE);
    }
    printf("Enter your DNA string (max 1000 nt), then press Enter:\n");
    if (!fgets(dna, MAX_LEN, stdin)) {
        perror("Error reading input");
        exit(EXIT_FAILURE);
    }
    count_and_print(dna);
    free(dna);
    return 0;
}
