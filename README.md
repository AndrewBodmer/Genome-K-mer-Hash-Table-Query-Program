This program reads a genome file, combines it into one long DNA string, and stores all k-length substrings (k-mers) in a hash table along with their positions. 
It then processes query commands to search for sequences in the genome, allowing for a specified number of mismatches. 
When a match is found, it prints the position, the number of mismatches, and the matching genome substring; otherwise, it prints “No Match.”
