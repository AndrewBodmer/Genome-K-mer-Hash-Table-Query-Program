#ifndef hash_h
#define hash_h
#include <vector>

class Hash{
public:
    //*CONSTRUCTORS
    Hash(){
    }

    Hash(int aK, int aSize, float anOccupancy){
        size = aSize;
        table.resize(size);
        numKeys = 0; 
        k = aK;
        occupancy = anOccupancy;
        }
    
    Hash& operator=(Hash hash){
        size = hash.size;
        numKeys = hash.numKeys;
        k = hash.k;
        occupancy = hash.occupancy;
        table.resize(hash.size);
        for(unsigned int i=0; i<hash.table.size(); i++){ //iterates through all buckets
            for(unsigned int j=0; j<hash.table[i].size(); j++){ //iterates through all items in each bucket
                table[i][j] = hash.table[i][j]; //copies values from original hash table to new one
            }
        }
        return *this;
    }


    //*HASHING
    int hashFunc(const std::string& kmer){
        unsigned long hash = 0;
        for(unsigned int i=0; i<kmer.size(); i++){ //iterates through the length of the kmer, exponentially increasing kmer
            hash = (hash*131) + kmer[i]; //the hash is reliant upon each character and the position they are in
        }
        int index = hash % size;
        return index;
    }


    //*ACCESSORS
    std::vector<std::vector<std::pair<std::string, int>>>& getTable(){
        return table;}

    int getNumKeys(){return numKeys;}

    int getSize() {return size;}

    float getOcc(){return occupancy;}


    //*MODIFIERS
    void insert(std::string& kmer, int pos){
        numKeys++;
        int index = hashFunc(kmer);
        table[index].push_back(make_pair(kmer, pos));
    }

    void resize(){
        size *= 2;
        std::vector<std::vector<std::pair<std::string, int>>> newTable(size);
        for(unsigned int i=0; i<table.size(); i++){
            for(unsigned int j=0; j<table[i].size(); j++){
                int index = hashFunc(table[i][j].first);
                newTable[index].push_back(table[i][j]);
            }
        }
        table = newTable;
    }


private:
    int size;
    int numKeys;
    int k;
    float occupancy;
    std::vector<std::vector<std::pair<std::string, int>>> table;
};

#endif