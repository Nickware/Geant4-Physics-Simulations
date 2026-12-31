#include "G4GDMLParser.hh"
#include "G4RunManager.hh"
#include "G4SystemOfUnits.hh"

#include <cstdlib>
#include <iostream>

int main(int argc, char** argv) {
  const char* path = argc > 1 ? argv[1] : "/workspace/app/smoke.gdml";
  G4GDMLParser parser;
  parser.Read(path, false);
  if (parser.GetWorldVolume() == nullptr) {
    std::cerr << "GDML parser did not return a world volume: " << path << '\n';
    return EXIT_FAILURE;
  }
  std::cout << "GDML_OK world=" << parser.GetWorldVolume()->GetName() << '\n';
  return EXIT_SUCCESS;
}
