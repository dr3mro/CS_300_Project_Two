/*
 * Author: Amr Osman <amr.osman@snhu.edu>
 * date: 2026-12-07
 * SNHU CS300 - 7-1 Submit Project Two
 */

#include <filesystem>
#include <iostream>

class CourseDataProvider {
public:
};

class DataStore {
public:
};

class HashTable {
public:
  HashTable() {}
};

class FileReader {
public:
  static bool isFile(const std::string &filename);
};

bool FileReader::isFile(const std::string &filename) {
  std::filesystem::path path = std::filesystem::path(filename);
  return std::filesystem::exists(path) &&
         std::filesystem::is_regular_file(path);
}

class Course {
public:
  Course() {}
};

class Presenter {
public:
  Presenter() {}
};

/**
 * Displays the menu to the user.
 */
class Menu {
public:
  void showMenu();
};

void Menu::showMenu() {

  std::cout << "Menu: " << std::endl;
  std::cout << "1. Load Data" << std::endl;
  std::cout << "2. Exit" << std::endl;
}

class DataController {
public:
  DataController(const std::string &filename) : filename(filename) {}
  void initialize();

private:
  const std::string filename;
};

void DataController::initialize() {}

/**
 * Manages the user interface.
 */

class UIController {
public:
  UIController() {}
  void initialize();
};

void UIController::initialize() {}

/*
 *
 *
 */
class App {
public:
  App(const std::string &filename) : filename(filename) {}
  int run(); // this is the main entry point

private:
  const std::string filename;
  std::unique_ptr<UIController> uIController;
  std::unique_ptr<DataController> dataController;
};

int App::run() {

  uIController = std::make_unique<UIController>();
  dataController = std::make_unique<DataController>(filename);

  uIController->initialize();
  dataController->initialize();

  return 0;
}

/*
 *
 */
int main(int argc, char *argv[]) {
  // Check if the user requested help
  if (argc == 2 &&
      (std::string(argv[1]) == "-h" || std::string(argv[1]) == "--help")) {
    // Print usage message and exit with success
    std::cout << "Usage: " << argv[0] << " <filename>" << std::endl;
    return 0;
  }

  // Check command line arguments, user should provide a csv file as an argument
  if (argc != 2) {
    // If no filename is provided, print usage message and exit with error
    std::cerr << "Error: No filename provided" << std::endl;
    std::cerr << "Usage: " << argv[0] << " <filename>" << std::endl;
    return 1; // Exit with error if no filename is provided
  }

  // assign the filename from the command line argument
  std::string filename = argv[1];

  // Check if the file exists and is a regular file
  if (!FileReader::isFile(filename)) {
    // If the file does not exist or is not a regular file,
    // print error message and exit with error
    std::cerr << "Error: File not found" << std::endl;
    return 1;
  }

  std::unique_ptr<App> app = std::make_unique<App>(filename);
  int status = app->run();
  return status;
}
