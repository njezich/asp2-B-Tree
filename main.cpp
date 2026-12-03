#include "BTree.h"

int main()
{
    BTree x(4);
    
    x.insert({ 23, "Marko" });
    
    x.insert({ 11, "Petar" });
    std::cout << "bravo majmune\n";
    x.insert({ 45, "Ana" });
    x.insert({ 7, "Jovan" });
    
    std::cout << "Nakon 4 umetanja:\n";
    x.print();

    x.insert({ 19, "Nikola" });
    x.insert({ 31, "Milan" });
    x.insert({ 56, "Stefan" });
    x.insert({ 3, "Luka" });

    std::cout << "\nNakon 8 umetanja:\n";
    x.print();

    x.insert({ 15, "Ivan" });
    x.insert({ 27, "Nemanja" });
    x.insert({ 38, "Filip" });
    x.insert({ 62, "Vuk" });
     
    std::cout << "\nNakon 12 umetanja:\n";
    x.print();
    x.remove({ 23, "Marko" });
    x.print();

    return 0;
}