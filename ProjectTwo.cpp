/*
 * Author: Amr Osman <amr.osman@snhu.edu>
 * date: 2026-12-07
 * SNHU CS300 - 7-1 Submit Project Two
 */

#include <filesystem>
#include <functional>
#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>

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

class DataController {
public:
  DataController(const std::string &filename) : filename(filename) {}
  void initialize();

private:
  const std::string filename;
};

void DataController::initialize() {}

/**
 * Displays the menu to the user.
 */
class Menu {
public:
  void initialize(
      std::vector<std::pair<std::string, std::function<void()>>> &_menuItems);

  void runMenu();

private:
  void showMenu();
  std::vector<std::pair<std::string, std::function<void()>>> *menuItems;
};

/**
 * Manages the user interface.
 */

class App;
class UIController {
public:
  UIController() {}
  void initialize(App *app);
  int run();

private:
  std::unique_ptr<Menu> menu;
  std::vector<std::pair<std::string, std::function<void()>>> menuItems;
};

/*
 *
 *
 */
class App {
  friend class UIController;

public:
  App(const std::string &filename) : filename(filename) {}
  int run(); // this is the main entry point

private:
  void actionLoadData();
  void actionPrintCourseList();
  void actionPrintCourse();
  void actionExit();

private:
  const std::string filename;
  int exit_code = 1;
  std::unique_ptr<UIController> uIController;
  std::unique_ptr<DataController> dataController;
};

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

/*
 * Menu class
 */
void Menu::initialize(
    std::vector<std::pair<std::string, std::function<void()>>> &_menuItems) {
  menuItems = &_menuItems;
}

void Menu::showMenu() {
  std::cout << "Menu: " << std::endl;
  for (size_t i = 0; i < menuItems->size(); ++i) {
    std::cout << i + 1 << ". " << menuItems->at(i).first << std::endl;
  }
}

void Menu::runMenu() {
  size_t choice;
  do {
    showMenu();
    std::cout << "Enter your choice: ";
    std::cin >> choice;
    if (choice > 0 && choice <= menuItems->size()) {
      menuItems->at(choice - 1).second();
    }
  } while (choice != 0);
}

/*
 * IMPLEMENTATION
 */

/*
 * App class
 */
int App::run() {

  // create the UI controller and data controller
  uIController = std::make_unique<UIController>();
  dataController = std::make_unique<DataController>(filename);

  // initialize the UI controller and data controller
  uIController->initialize(this);
  dataController->initialize();

  // run the UI controller loop
  uIController->run();

  return exit_code;
}

void App::actionLoadData() {}
void App::actionPrintCourseList() {}
void App::actionPrintCourse() {}
void App::actionExit() { exit_code = 0; }

/*
 * UIController class
 */
void UIController::initialize(App *app) {
  menuItems = {
      {"Load Data Structure.", std::bind(&App::actionLoadData, app)},
      {"Print Course List.", std::bind(&App::actionPrintCourseList, app)},
      {"Print Course.", std::bind(&App::actionPrintCourse, app)},
      {"Exit.", std::bind(&App::actionExit, app)}};
  menu = std::make_unique<Menu>();
  menu->initialize(menuItems);
}

int UIController::run() {
  menu->runMenu();

  return 0;
}
