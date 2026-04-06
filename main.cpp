#include <iostream>
#include <fstream>
#include <vector>
#include "hash.h"

void readGenome(const std::string& file, std::string& meganome, Hash& hashTable, int k){
    std::ifstream genome(file);
    std::string str;
    while(genome >> str){ //puts whole genome into one large string
        meganome += str;}
    int genomeSize = meganome.length();
    for(int i=0; (i+k)<genomeSize; i++){ //iterates thru every character in the genome
        std::string kmer = meganome.substr(i, k);
        hashTable.insert(kmer, i);
    }
    float currOccupancy = float(hashTable.getNumKeys())/float(hashTable.getSize());
    while(currOccupancy > hashTable.getOcc()){ //checks to see if occupancy level has been exceeded
        hashTable.resize(); //if so, table resizes and repeats until occupancy is at acceptable level
        currOccupancy = float(hashTable.getNumKeys())/float(hashTable.getSize());
    }
}

bool checkMatch(const std::string& possibleMatch, const std::string& query, int maxMismatch, int& realMismatch){
    for(unsigned int i=0; i<query.size(); i++){ //iterates thru whole query
        if(query[i] != possibleMatch[i]){ //if the match isn't equal to the query at any point, # of mismatches in incremented
            realMismatch++;
        }
    }
    if(realMismatch <= maxMismatch){ //match has number of mismatches within bounds, the match is outputed
        return true;
    }
    return false; //match has too many mismatches
}

void checkQ(Hash& hash, int mismatches, const std::string& query, const std::string& meganome, int k){
    int matches = 0;
    std::string queryKmer = query.substr(0, k);
    int hashBucket = hash.hashFunc(queryKmer);
    std::vector<std::vector<std::pair<std::string, int>>> table = hash.getTable();
    for(unsigned int i=0; i<table[hashBucket].size(); i++){ //iterates through every kmer in bucket to find correct one
        if(table[hashBucket][i].first != queryKmer){ //if it is not the correct kmer, move to next
            continue;}
        int kmerPos = table[hashBucket][i].second;
        std::string match = meganome.substr(kmerPos, query.size());
        int numMis = 0; //number of mismatches between the query and possible match
        if(checkMatch(match, query, mismatches, numMis)){ //checks number of mismatches between potential match and query
            std::cout << kmerPos << " " << numMis << " " << match << std::endl;
            matches++;
        }
    }
    if(matches == 0){ //there are no matches in genome
        std::cout << "No Match" << std::endl;
    }
    
}

int main(){
    std::string comm, file, meganome;
    int k;
    int hashSize = 100;
    float occupancy = .5;
    Hash hashTable;
    meganome = "";
    while(std::cin >> comm){ //reads all commands from input
        if(comm == "genome"){ //initializes genome file name
            std::cin >> comm;
            file = comm;
        } else if(comm == "table_size"){ //initializes table size
            std::cin >> comm;
            hashSize = stoi(comm);
        } 
        else if(comm == "occupancy"){ //initializes occupancy
            std::cin >> comm;
            occupancy = stof(comm);
        } 
        else if(comm == "kmer"){
            std::cin >> comm; //initializes k and reads the genome file
            k = stoi(comm);
            hashTable = Hash(k, hashSize, occupancy);
            readGenome(file, meganome, hashTable, k);
        }
        else if(comm == "query"){ //processes query requests
            std::cin >> comm;
            int mismatch = stoi(comm);
            std::cin >> comm;
            std::cout << "Query: " << comm << std::endl;
            checkQ(hashTable, mismatch, comm, meganome, k);
        } 
        else if(comm == "quit"){ //ends program
            break;
        }
    }
}