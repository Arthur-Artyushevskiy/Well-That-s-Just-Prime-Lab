
#include <iostream>
#include <string>
#include <vector>
#include <cassert>
using namespace std;

class Factorizer{
    
public:
    
    //The list of primes
    vector<long long> primes = {};
    
    //A prime number that I will use for this lab
    long long prime{2};
   
    vector<long long> primeFactors(long long num){
        //checks if the number is less than 1
        if(num <=1){
            return primes;
        }
        if(num % prime < 1){ // checks if there is a remainder when num is divided by a prime
            primes.push_back(prime);
            primeFactors(num / prime); // calls the primeFactors function with a new value of num
        }
        else{ // if there is a remainder then we go to the next number which can be a prime one
            prime++;
            primeFactors(num);
        }
        return primes;
    }
    
    
    
    bool isPrime(long long num){ // checks if the number is prime
        vector<long long> copy = primeFactors(num);
        if(num != 1|| num != 0){
            if(copy.size() == 1){
                reset();
                return true;
            }
        }
        reset();
        return false;
        
        
    }
    
    bool isComposite(long long num){ // checks if the number is composite
        vector<long long> copy = primeFactors(num);
        if(num != 1|| num != 0){
            if(copy.size() > 1){
                reset();
                return true;
            }
        }
        reset();
        return false;
        
        
    }
    
    double reduce(long long num1, long long num2){
        vector<long long> v1 = primeFactors(num1); // the list of primes for the num1
        reset();
        vector<long long> v2 = primeFactors(num2); // the list of primes for the num2
        reset();
        double temp_num1{1.00}; // temporary double numbers
        double temp_num2{1.00};
        
        if(num2 != 0){
            
            if(v1 != v2){ // check if both vectors are the same (basically if both numbers are the same)
                
                if(v1.size() == 1 || v2.size() == 1){ // check if one of the numbers is a prime number
                    return (double)num1/ (double)num2; // return a fraction of two original numbers
                }
                
                // travers through both vectors to find common numbers
                for(int n1{0}; n1 < v1.size(); n1++){
                    for(int n2{0}; n2 < v2.size(); n2++){
                        if(n1 == n2){
                            v1.erase(v1.begin() + n1);
                            v2.erase(v2.begin() + n2);
                        }
                    }
                }
                // find the sum of all of the remaining numbers or number
                for(auto n1 : v1){
                    temp_num1= temp_num1 * n1;
                }
                
                // find the sum of all of the remaining numbers or number
                for(auto n2 : v2){
                    temp_num2= temp_num2 * n2;
                }
            }
            else{
                return 1; // return 1 if both vectors are the same
            }
            reset();
            return temp_num1/temp_num2;
            
        }
        return -1;
    }
    
    // reset the parameters
    
     void reset(){
     primes = {};
     prime = 2;
     
     }
     
};

int main(int argc, const char * argv[]) {
    // insert code here...
    Factorizer factorizer{};
    vector<long long> v1 = {3,3};
    vector<long long> v2 = {2,5};
    
    
    assert(factorizer.primeFactors(0).empty() == true); // will return the ArrayList []
    factorizer.reset();
    assert(factorizer.primeFactors(1).empty() == true); // will return the ArrayList []
    factorizer.reset();
    assert(factorizer.primeFactors(9) == v1);
    factorizer.reset();
    assert(factorizer.primeFactors(3)[0] == 3); // will return the ArrayList [3, 3]
    factorizer.reset();
    assert(factorizer.primeFactors(14071)[0] == 14071); // will return the ArrayList [3, 3]
    factorizer.reset();
    assert(factorizer.primeFactors(10) == v2); // will return the ArrayList [2, 5]
    factorizer.reset();
    assert(factorizer.primeFactors(37)[0] == 37);
    factorizer.reset();
    assert(factorizer.primeFactors(911)[0] == 911);
    factorizer.reset();
    
    assert(factorizer.isPrime(36) == false); // Returns false
    
    assert(factorizer.isPrime(12) == false); // Returns false
    
    assert(factorizer.isPrime(17) == true); // Returns true
    
    assert(factorizer.isPrime(1) == false); // Returns false
    
    assert(factorizer.isPrime(0) == false); // Returns false
    
    cout << endl;
    
    assert(factorizer.isComposite(36) == true); // Returns true
    
    assert(factorizer.isComposite(12) == true); // Returns true
    
    assert(factorizer.isComposite(17) == false); // Returns false
    
    assert(factorizer.isComposite(1) == false); // Returns false
    
    assert(factorizer.isComposite(0) == false); // Returns false
    
    cout << endl;
    
    assert(factorizer.reduce(36, 12) == 3);// Returns "3"
    
    assert(factorizer.reduce(12, 12) == 1); // Returns "1"
    
    assert(factorizer.reduce(4, 1) == 4);
    
    assert(abs(factorizer.reduce(12, 14) - 0.857143) <= 0.001);
    
    assert(abs(factorizer.reduce(12, 37) - 0.324324) <= 0.001);
    
    assert(factorizer.reduce(4, 0) == -1);
    
    
    
    return 0;
}
