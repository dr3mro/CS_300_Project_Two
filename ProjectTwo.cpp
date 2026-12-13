/*
 * Author: Amr Osman <amr.osman@snhu.edu>
 * Date: 2026-12-07
 * SNHU CS300 - 7-1 Submit Project Two
 * This program needs c++20 compiler support
 */
/******************************************************************************************
 * include of needed headers
 ******************************************************************************************/
#include <algorithm>   // std::transform
#include <cctype>      // std::tolower
#include <filesystem>  // std::filesystem::path
#include <fstream>     // std::ifstream
#include <functional>  // std::function
#include <iostream>    // std::cout, std::endl
#include <list>        // std::list
#include <memory>      // std::unique_ptr
#include <optional>    // std::optional
#include <sstream>     // std::stringstream
#include <string>      // std::string
#include <vector>      // std::vector

/*
 * sString is a subclass of std::string that provides additional string manipulation methods.
 * like trim(), toLower(), toUpper(), equalsIgnoreCase() and lessIgnoreCase()
 */

class sString : public std::string {
 public:
  // converts the string to a std::string
  std::string toString() const { return std::string(*this); }

  // true if both strings are equal ignoring case (no temporary strings)
  bool equalsIgnoreCase(const std::string& str) const {
    if (size() != str.size()) return false;
    return std::equal(begin(), end(), str.begin(),
                      [](unsigned char x, unsigned char y) { return std::tolower(x) == std::tolower(y); });
  }

  // true if this string comes before str ignoring case (used for sorting)
  bool lessIgnoreCase(const std::string& str) const {
    return std::lexicographical_compare(begin(), end(), str.begin(), str.end(), [](unsigned char x, unsigned char y) {
      return std::tolower(x) < std::tolower(y);
    });
  }

  // Converts the string to uppercase.
  sString toUpper() const {
    sString result(*this);
    // convert the string to uppercase
    std::transform(result.begin(), result.end(), result.begin(), [](unsigned char c) { return std::toupper(c); });
    return result;
  }

  // Converts the string to lowercase.
  sString toLower() const {
    sString result(*this);
    // convert the string to lowercase
    std::transform(result.begin(), result.end(), result.begin(), [](unsigned char c) { return std::tolower(c); });
    return result;
  }

  // return a copy without leading and trailing whitespace ("" if only whitespace)
  sString trim() const {
    const char* whitespace = " \t\r\n\f\v";
    size_t start = find_first_not_of(whitespace);
    if (start == std::string::npos) return sString();  // empty or only whitespace
    size_t end = find_last_not_of(whitespace);
    return sString(substr(start, end - start + 1));
  }

  sString() = default;                                     // Default constructor
  sString(const std::string& str) : std::string(str) {}    // Conversion constructor
  sString(const char* str) : std::string(str) {}           // Conversion constructor
  sString(const sString& str) : std::string(str) {}        // Copy constructor
  sString(sString&& str) : std::string(std::move(str)) {}  // Move constructor

  // Copy assignment operator
  sString& operator=(const sString& str) {
    std::string::operator=(str);
    return *this;
  }
  // Move assignment operator
  sString& operator=(sString&& str) {
    std::string::operator=(std::move(str));
    return *this;
  }

  // Compares this string to another string case-insensitively.
  bool operator<(const sString& str) const { return lessIgnoreCase(str); }

  // Compares this string to another string case-insensitively.
  bool operator==(const sString& str) const { return equalsIgnoreCase(str); }

  // Compares this string to another string case-insensitively.
  bool operator!=(const sString& str) const { return !equalsIgnoreCase(str); }
};

/******************************************************************************************
 * Purpose: the status of an operation, including whether it was successful and a message.
 ******************************************************************************************/
struct Status {
  bool ok{false};     // Whether the operation was successful.
  sString message{};  // The message associated with the status.
};

/*******************************************************************************************
 * Purpose: a CSV file with line count, validity, fileName and data.
 ******************************************************************************************/
struct Csv {
  size_t lineCount{};   // The number of lines in the CSV file.
  bool isValid{false};  // Whether the CSV file is valid.
  sString fileName{};   // The name of the CSV file.
  sString data{};       // The data in the CSV file.
};

/*******************************************************************************************
 * Purpose: a course with a course code, name, and prerequisites.
 * @param courseCode The course code of the course.
 * @param courseName The name of the course.
 * @param prerequisites The prerequisites of the course.
 ******************************************************************************************/

struct Course {
  Course(const sString& courseCode, const sString& courseName, std::list<Course*> prerequisites)
      : courseCode(courseCode), courseName(courseName), prerequisites(prerequisites) {}
  Course() = delete;  // default constructor to protect against empty courses
  virtual ~Course() = default;
  Course(const Course&) = default;             // copy constructor
  Course(Course&&) = default;                  // move constructor
  Course& operator=(const Course&) = default;  // copy assignment operator
  Course& operator=(Course&&) = default;       // move assignment operator

  // convert the course to a detailed string representation
  sString toDetailedString() const {
    std::stringstream sstream;
    sstream << courseCode << ", " << courseName << std::endl;
    sstream << "Prerequisites: ";

    // if there are no prerequisites, display "None"
    if (prerequisites.empty()) {
      sstream << "None";
    } else {
      // display its code and name
      sstream << std::endl;
      for (const auto prereq : prerequisites) {
        if (prereq == nullptr) {
          sstream << '\t' << "---| DELETED |---" << std::endl;
        } else if (prereq->removed) {
          sstream << '\t' << prereq->toString() << " (removed)" << std::endl;
        } else {
          sstream << '\t' << prereq->toString() << std::endl;
        }
      }
    }
    return sstream.str();
  }
  // convert the course to a string representation
  sString toString() const {
    std::stringstream sstream;
    sstream << courseCode << ", " << courseName;
    return sstream.str();
  }

  // equality and inequality operators
  bool operator==(const Course& other) const { return this->courseCode.equalsIgnoreCase(other.courseCode); }
  bool operator==(const sString& other) const { return this->courseCode.equalsIgnoreCase(other); }
  bool operator!=(const Course& other) const { return !(*this == other); }
  bool operator!=(const sString& other) const { return !(*this == other); }

  sString courseCode;                // the course code of the course
  sString courseName;                // the name of the course
  std::list<Course*> prerequisites;  // the prerequisites of the course
  bool removed{false};               // soft delete flag (Tombstone)
};

/******************************************************************************************
 * Purpose: a menu item with an ID, display text, and action.
 ******************************************************************************************/

struct MenuItem {
  MenuItem() = delete;                             // default constructor is deleted to prevent empty item
  MenuItem(const MenuItem&) = default;             // copy constructor is defaulted to allow copying
  MenuItem(MenuItem&&) = default;                  // move constructor is defaulted to allow moving
  MenuItem& operator=(const MenuItem&) = default;  // copy assignment operator is defaulted to allow copying
  MenuItem& operator=(MenuItem&&) = default;       // move assignment operator is defaulted to allow moving
  MenuItem(size_t _id, const sString& _displayText, std::function<void()> _action)
      : id(_id), displayText(_displayText), action(_action) {}

  size_t id;                     // the ID of the menu item
  sString displayText;           // the display text of the menu item
  std::function<void()> action;  // the action to perform when the menu item is selected
};

/******************************************************************************************
 * Purpose: Displays the course list and course details to the user.
 ******************************************************************************************/
class DataPresenter {
 public:
  void displayCourseList(const std::vector<const Course*>& courses) const;  // displays the course list to the user
  void displayCourseDetails(const Course* course) const;                    // displays the course details to the user
};

/*******************************************************************************************
 * Purpose: Represents a data store for storing and retrieving course data.
 * it's simply a chained hash map of course codes to Course pointers.
 ******************************************************************************************/
class DataStore {
  struct Node {  // Purpose: a node in the hash map
    Course* course;
    Node* next;
  };

 public:
  // At least 41 buckets (the next prime after 37) to reduce collisions and keep it non-zero
  DataStore(size_t _bucketSize) : bucketSize(nextPrime(std::max(_bucketSize, size_t(37)))) {
    // std::cout << "DataStore: bucketSize=" << _bucketSize << " -> nextPrime=" << this->bucketSize << std::endl;
    buckets.resize(bucketSize);
  }
  DataStore() = delete;                             // default constructor is deleted
  DataStore(const DataStore&) = delete;             // copy constructor is deleted
  DataStore(DataStore&&) = delete;                  // move constructor is deleted
  DataStore& operator=(const DataStore&) = delete;  // copy assignment operator is deleted
  DataStore& operator=(DataStore&&) = delete;       // move assignment operator is deleted
  ~DataStore();                                     // destructor

  bool addCourse(Course* course);  // adds a course to the data store
  /*
   * Both removeCourse and deleteCourse use the same hash index to find the course to remove.
   * removeCourse marks the course as removed, while deleteCourse frees the course's memory.
   * deleteCourse leaves prerequisite pointers of other courses dangling
   * so it can cause use-after-free errors if prerequisites still point to the deleted course.
   * Anyways, both are not used in the Application and only implemented for testing purposes.
   */
  void removeCourse(const sString& code);  // removes a course from the data store (soft delete)
  void deleteCourse(const sString& code);  // Permanently deletes a course (unsafe if other courses reference it)

  const std::optional<const Course*> get(const sString& code);  // get a course by code
  const std::vector<const Course*>& getAll();                   // returns a list of all courses

  void initSortedList();  // creates a sorted list of all courses

  // FOR DEBUGGING ONLY [cmake -S . -B build -DCOURSE_DEBUG=ON]
  void debug();  // prints the contents of the hash map and sorted list

 private:
  // partitions a vector of Course* for the QuickSort algorithm
  size_t partition(std::vector<const Course*>& courses, size_t low, size_t high);
  // Sorts coursesList in place by course code (QuickSort)
  void quickSort(std::vector<const Course*>& courses, size_t low, size_t high);

  void initList();  // creates a list of all courses

  void sort();  // sorts the list of all courses

  bool isPrime(const size_t number);  // returns true if number is prime

  size_t nextPrime(const size_t number);  // returns the next prime number greater than number

  size_t hash(const sString& code);  // computes the hash of a course code

  // private variables
  size_t bucketSize{37};                   // the size of the hash map buckets
  std::vector<Node*> buckets;              // the hash map buckets
  std::vector<const Course*> coursesList;  // the sorted list of courses
  bool isCourseListCurrent = false;        // whether the course list is up-to-date
};

/******************************************************************************************
 * Purpose: reads a whole file into a string
 ******************************************************************************************/
class FileReader {
 public:
  static Status isValidFile(const sString& filename);  // checks if the file exists and is a regular file
  static sString readFile(const sString& filename,
                          Status& status);  // reads the file and returns its contents as a string
};

/******************************************************************************************
 * Purpose: parses a CSV file into a Csv object
 ******************************************************************************************/
class CsvReader {
 public:
  static Csv readCsvFile(const sString& filename, Status& status);  // reads the CSV file and returns a Csv object
  static std::optional<std::unique_ptr<DataStore>> parseCsv(const Csv& csv,
                                                            Status& status);  // parses the CSV content into a DataStore
 private:
  static Status isValidCsv(const sString& content);                   // checks if the CSV content is valid
  static std::optional<Course*> parseCourse(const sString& rawline);  // parses a raw line into a Course object
};

/* *****************************************************************************************
 * Purpose: controls the loading and parsing of CSV data
 *******************************************************************************************/
class DataController {
 public:
  DataController(std::optional<sString>& filename) : filename(filename) {}  // constructor
  bool loadData();                                                          // loads the CSV data into the DataStore
  const std::vector<const Course*>& getCourses();                           // returns the vector of courses ref
  std::optional<const Course*> findCourse(const sString& code);             // finds a course by code
  bool isDataLoaded() const { return dataLoaded; }                          // returns whether the data has been loaded

 private:
  std::unique_ptr<DataStore> dataStore;  // the data store for the courses
  std::optional<sString>& filename;      // the filename of the CSV data
  bool dataLoaded = false;               // whether the data has been loaded
};

/*******************************************************************************************
 * Purpose: displays the menu to the user and handles user input
 ******************************************************************************************/
class Menu {
 public:
  void initialize(std::vector<MenuItem>& _menuItems);  // initializes the menu with the given menu items
  void runMenu();                                      // runs the menu loop
  void stop();                                         // stops the menu loop

 private:
  void showMenu();                             // shows the menu to the user
  bool running = true;                         // whether the menu is running
  std::vector<MenuItem>* menuItems = nullptr;  // the menu items to display
};

/*******************************************************************************************
 * Purpose: Manages the user interface.
 ******************************************************************************************/
class UIController {
 public:
  UIController() = default;                                              // default constructor
  void initialize();                                                     // initializes the UI controller
  void run();                                                            // runs the UI controller
  void requestExit();                                                    // requests the menu to exit
  void setMenuItems(std::unique_ptr<std::vector<MenuItem>> _menuItems);  // sets the menu items to display

 private:
  std::unique_ptr<Menu> menu;       // the menu to display
  std::vector<MenuItem> menuItems;  // the menu items to display
};

/******************************************************************************************
 * Purpose: The application class (orchestrates the UI and data controllers).
 ******************************************************************************************/
class App {
 public:
  App(std::optional<sString>& filename, std::optional<sString>& csvpath)
      : filename(filename), csvpath(csvpath) {}  // constructor
  void run();                                    // this is the main entry point

 private:
  void initializeUI();                                             // initializes the menu system
  void actionLoadData();                                           // loads the data from the file
  void actionPrintCourseList();                                    // prints the list of courses
  void actionPrintCourse();                                        // prints the details of a course
  void actionExit();                                               // exits the application
  std::vector<sString> getAvailableFiles(const sString& csvpath);  // returns a list of available CSV files
  std::optional<sString> promptForFilename();                      // prompts the user for a filename
 private:
  std::optional<sString>& filename;                // the filename of the CSV data
  std::optional<sString>& csvpath;                 // the path of the CSV data
  std::unique_ptr<UIController> uIController;      // the user interface controller
  std::unique_ptr<DataController> dataController;  // the data controller
  std::unique_ptr<DataPresenter> dataPresenter;    // the data presenter
};

/*******************************************************************************************
 * Purpose: print the usage message
 *******************************************************************************************/
void printUsage(char* executable) {
  std::cout << "Usage: " << std::endl;
  std::cout << executable << " -f <filename>" << std::endl;
  std::cout << executable << " -h | --help" << std::endl;
  std::cout << executable << " -p <csvpath>" << std::endl;
  std::cout << std::endl;
}

/******************************************************************************************
 * Purpose: ( MAIN ) Entry point of the application.
 ******************************************************************************************/
int main(int argc, char* argv[]) {
  std::vector<sString> args(argv + 1, argv + argc);
  std::optional<sString> filename;
  std::optional<sString> csvpath;

  for (size_t i = 0; i < args.size(); ++i) {
    if (args[i].toString() == "-f") {
      if (++i < args.size()) {
        filename = args[i];
        std::cout << "File selected: " << *filename << std::endl;
        Status status;
        // Check if the file exists and is a regular file
        CsvReader::readCsvFile(*filename, status);
        if (!status.ok) {
          std::cerr << status.message << std::endl;
          return 1;
        }
      } else {
        std::cerr << "No filename provided" << std::endl;
        return 1;
      }

    } else if (args[i].toString() == "-p") {
      if (++i < args.size()) {
        csvpath = args[i];
        std::filesystem::path path = std::filesystem::path(csvpath->toString());
        if (!std::filesystem::exists(path) || !std::filesystem::is_directory(path)) {
          std::cerr << "Invalid path: " << path << std::endl;
          return 1;
        }
      } else {
        std::cerr << "No CSV path provided" << std::endl;
        return 1;
      }
    } else if (args[i].toString() == "-h" || args[i].toString() == "--help") {
      printUsage(argv[0]);
      return 0;
    } else {
      std::cerr << "Invalid argument: " << args[i] << std::endl;
      return 1;
    }
  }

  // Create the app
  std::unique_ptr<App> app = std::make_unique<App>(filename, csvpath);
  app->run();  // run the app
  return 0;
}

/******************************************************************************************
 *                                        IMPLEMENTATION                                  *
 ******************************************************************************************/

/******************************************************************************************
 * Purpose: Initializes the menu with the given menu items.
 *
 * Parameters:
 *   _menuItems: The menu items to display.
 ******************************************************************************************/
void Menu::initialize(std::vector<MenuItem>& _menuItems) { menuItems = &_menuItems; }

/******************************************************************************************
 * Purpose: Displays the menu to the user.
 *
 * Parameters:
 *   None.
 ******************************************************************************************/
void Menu::showMenu() {
  std::cout << std::endl << "Menu:" << std::endl;

  // Display each menu item with its ID and display text
  for (auto it = menuItems->begin(); it != menuItems->end(); ++it) {
    std::cout << it->id << ". " << it->displayText << std::endl;
  }
  std::cout << std::endl;
}

/******************************************************************************************
 * Purpose: Runs the menu loop, showing the menu and handling user input.
 *
 * Parameters:
 *   None.
 ******************************************************************************************/
void Menu::runMenu() {
  // Run the menu loop until the user chooses to quit
  bool validChoice = false;                          // Flag to indicate a valid menu choice
  if (menuItems == nullptr || menuItems->empty()) {  // Check if the menu is empty
    std::cerr << "Menu is empty." << std::endl;
    return;  // Exit the menu loop if the menu is empty
  }

  sString line;
  while (running) {  // main menu loop
    showMenu();      // show the menu to the user
    std::cout << "What would you like to do? ";
    if (!std::getline(std::cin, line)) break;  // read the user's input

    std::stringstream iss(line);  // parse the user's input
    size_t choice;                // the user's menu choice
    char extra;                   // any extra characters in the input
    if (line.find('-') != sString::npos || !(iss >> choice) || (iss >> extra)) {
      std::cout << "Invalid input, enter a number.\n";  // invalid input, prompt the user to enter a number
      continue;
    }
    // check if the choice is valid and perform the corresponding action
    for (MenuItem& item : *menuItems) {
      validChoice = (item.id == choice);
      if (validChoice) {
        item.action();  // run the action associated with the menu item
        break;
      }
    }
    if (!validChoice) {  // the choice is not valid, display an error message
      std::cerr << choice << " is not a valid option." << std::endl;
    }
  }
}

/******************************************************************************************
 *  Purpose: Stops the menu loop by setting the running flag to false.
 *******************************************************************************************/
void Menu::stop() { running = false; }

/******************************************************************************************
 *  Purpose: Runs the application, creating the data controller and UI controller, and
 *           initializing the UI controller loop.
 ***************************************************************************************** */
void App::run() {
  dataController = std::make_unique<DataController>(filename);  // create the data controller
  uIController = std::make_unique<UIController>();              // create the UI controller
  dataPresenter = std::make_unique<DataPresenter>();            // create the data presenter

  // Load data if a filename is provided as an argument
  if (filename.has_value()) {
    dataController->loadData();
  }

  // initialize the UIcontroller
  initializeUI();

  // run the UI controller loop
  uIController->run();
}

/*
 * Initializes the menu items for the UI controller.
 * returns void
 * parameters:
 *  none
 *
 */
void App::initializeUI() {
  // create the menu items object
  auto menuItems = std::make_unique<std::vector<MenuItem>>();

  // create the menu items (id, display text, action)
  MenuItem loadDS = MenuItem(1, "Load Data Structure.", [this]() { this->actionLoadData(); });
  MenuItem printList = MenuItem(2, "Print Course List.", [this]() { this->actionPrintCourseList(); });
  MenuItem printCourse = MenuItem(3, "Print Course.", [this]() { this->actionPrintCourse(); });
  MenuItem quit = MenuItem(9, "Exit.", [this]() { this->actionExit(); });

  // Add the menu items to the menu
  menuItems->push_back(loadDS);
  menuItems->push_back(printList);
  menuItems->push_back(printCourse);
  menuItems->push_back(quit);

  // Set the menu items for the UI controller
  uIController->setMenuItems(std::move(menuItems));

  // Initialize the UI controller
  uIController->initialize();
}

/*******************************************************************************************
 * menu actions
 ******************************************************************************************/
/**
 * Loads the data from the CSV file.
 */
void App::actionLoadData() {
  if (filename.has_value() && dataController->isDataLoaded()) {
    std::cout << "A CSV file (" << filename.value()
              << ") is already loaded. Do you want to load a different file? (y/N): ";
    sString choice;
    if (!std::getline(std::cin, choice)) return;  // end of input: treat as "no"

    // skip leading spaces, then check the first character
    size_t pos = choice.find_first_not_of(" \t");
    if (pos == sString::npos || std::tolower(static_cast<unsigned char>(choice[pos])) != 'y') {
      return;  // empty or anything other than y/Y means "no"
    }
  }

  auto chosen = promptForFilename();
  if (!chosen.has_value() || chosen.value().empty()) return;

  std::optional<sString> previous = filename;  // the file that is loaded now (if any)
  filename = chosen;                           // loadData reads the shared filename

  std::cout << "Loading data...\n";
  if (!dataController->loadData()) {  // load failed: the old data is still loaded
    std::cerr << "Failed to load data, loaded data intact." << std::endl;
    filename = previous;  // so keep the old filename too
  }
}

/*******************************************************************************************
 * Prints the list of courses.
 ******************************************************************************************/
void App::actionPrintCourseList() {
  const auto& courses = dataController->getCourses();  // get the courses from the data controller
  dataPresenter->displayCourseList(courses);           // display the courses
}

/*******************************************************************************************
 * Prints the details of a course.
 ******************************************************************************************/
void App::actionPrintCourse() {
  // check if nothing to search yet
  if (!dataController->isDataLoaded()) {
    std::cout << "No courses available. Try to load course first." << std::endl;
    return;
  }

  sString code;
  std::cout << "What course do you want to know about? ";
  // use getline to read the course code
  do {
    if (!std::getline(std::cin, code)) return;
    code = code.trim();
    if (code.equalsIgnoreCase("q")) return;
    if (code.empty()) {
      std::cout << "What course do you want to know about? [q to quit] ";
    }
  } while (code.empty());

  // find the course by code
  std::optional<const Course*> course = dataController->findCourse(code);

  // if the course is found, display its details, otherwise display an error message
  if (course != std::nullopt) {
    dataPresenter->displayCourseDetails(course.value());
  } else {
    std::cout << "Course not found." << std::endl;
  }
}

/*******************************************************************************************
 * Exits the application.
 *****************************************************************************************/
void App::actionExit() {
  std::cout << "Thank you for using the course planner!" << std::endl;
  uIController->requestExit();  // requests the menu to exit loop
}

/*
 * generates a list of available CSV files in the current/csvpath directory
 * returns a vector of file names + "Manually type the filename ..." + "Back"
 */

std::vector<sString> App::getAvailableFiles(const sString& path) {
  std::vector<sString> options;

  try {
    // Iterate through the current directory and collect CSV files
    for (const auto& entry : std::filesystem::directory_iterator(std::filesystem::path(path.toString()))) {
      // keep only regular .csv files
      if (entry.is_regular_file() && (entry.path().extension() == ".csv")) {
        options.push_back(entry.path().filename().string());
      }
    }
    std::sort(options.begin(), options.end());
    options.push_back("Manually type the filename ...");
    options.push_back("Back");

  } catch (const std::filesystem::filesystem_error& e) {
    std::cerr << "Error accessing directory: " << e.what() << std::endl;
  } catch (...) {
    std::cerr << "Unknown error occurred." << std::endl;
  }
  return options;
}

/*
 *   prompt user to provide a filename or select from a list
 *   if no filename is provided, prompt the user to select from a
 *   list of available files in the current directory
 */
std::optional<sString> App::promptForFilename() {
  // If no path is provided, use the current directory
  sString path = csvpath.has_value() ? csvpath.value() : std::filesystem::current_path().string();
  path = path.trim();
  // List available CSV files in the current directory and append manual entry and back
  std::vector<sString> options = getAvailableFiles(path);

  // If the folder could not be read, return nullopt
  if (options.empty()) return std::nullopt;

  // print new line before the options
  std::cout << std::endl;

  size_t choice;  // User's choice of file index
  sString line;   // User's input line
  sString extra;  // Extra input (discarded)

  // Loop until a valid choice is made
  while (true) {
    // Display the available options
    std::cout << std::endl << "Available CSV files and options:" << std::endl;

    size_t index = 1;  // Index of the first option

    // Print the available options
    for (const auto& file : options) {
      std::cout << index++ << ". " << file << std::endl;
    }

    std::cout << std::endl;                                                   // Blank line before the prompt
    std::cout << "Select an option: " << 1 << "-" << options.size() << ": ";  // Prompt the user to select an option

    // Read the user's input line
    if (!std::getline(std::cin, line)) {
      return std::nullopt;
    }

    // Parse the user's input line
    std::istringstream iss(line);

    // Validate the user's input
    if (!(iss >> choice) || iss >> extra || choice < 1 || choice > options.size()) {
      std::cerr << "Error: Invalid choice" << std::endl;
      continue;  // ask again
    }

    if (choice == options.size()) {
      return std::nullopt;  // User selected "Back"
    }

    std::optional<sString> chosen;
    sString input;

    if (choice == options.size() - 1) {  // User selected "Manually type the filename"
      std::cout << "Please enter the filename with path: ";

      if (!std::getline(std::cin, input)) return std::nullopt;
      input = input.trim();  // trim the typed name before joining it to the path
      if (input.empty()) continue;

      chosen =
          (std::filesystem::path(path.toString()) / input.toString()).string();  // User typed the filename manually
    } else {
      chosen = (std::filesystem::path(path.toString()) / options.at(choice - 1).toString())
                   .string();  // User selected a file from the list
    }

    std::cout << "File selected: " << chosen.value() << std::endl;
    return chosen;
  }
}
/*******************************************************************************************
 * UIController class
 ******************************************************************************************/
/*******************************************************************************************
 * Initializes the UI controller
 *******************************************************************************************/

void UIController::initialize() {
  // Initialize the menu
  menu = std::make_unique<Menu>();
  // Initialize the menu items
  menu->initialize(menuItems);
}

/******************************************************************************************
 * Purpose: Runs the UI controller, displaying the menu and handling user input.
 ******************************************************************************************/
void UIController::run() {
  std::cout << std::endl << "Welcome to the course planner." << std::endl;
  menu->runMenu();  // run the menu loop
}

/******************************************************************************************
 * Purpose: Requests the menu to exit.
 ******************************************************************************************/
void UIController::requestExit() { menu->stop(); }

/*
 * Sets the menu items to display.
 *
 */
void UIController::setMenuItems(std::unique_ptr<std::vector<MenuItem>> _menuItems) {
  menuItems = std::move(*_menuItems);
}

/******************************************************************************************
 * Purpose: Validates if the given filename is a valid file.
 * Parameters:
 *   - filename: The path of the file to validate.
 * Returns: A Status object indicating whether the file is valid and the associated message.
 ******************************************************************************************/
Status FileReader::isValidFile(const sString& filename) {
  Status status;

  // create a path object from the filename
  std::filesystem::path path = std::filesystem::path(filename.toString());

  // Checks if the file exists and is a regular file.
  if (std::filesystem::exists(path) && std::filesystem::is_regular_file(path)) {
    status = {true, "OK: File is found."};
  } else {
    status = {false, "Error: File not found."};
  }
  return status;
}

/*******************************************************************************************
 * Purpose: Reads the contents of a file and returns it as a string.
 * Parameters:
 *   - filename: The path of the file to read.
 *   - status: A Status object to store the result of the operation.
 * Returns: The contents of the file as a string, or an empty string if the file is invalid.
 *********************************************************************************************/
sString FileReader::readFile(const sString& filename, Status& status) {
  status = isValidFile(filename);  // validates the file and updates the status
  if (!status.ok) {                // if the file is invalid, return an empty string
    return sString();
  }

  // reads the file and returns its contents as a string
  std::stringstream ss;
  sString line;
  std::ifstream file(filename);
  while (std::getline(file, line)) {  // reads each line of the file and appends it to the stringstream
    ss << line << std::endl;
  }
  status = {true, "OK: File exists"};  // updates the status to indicate success
  return ss.str();                     // returns the contents of the file as a string
}

/*******************************************************************************************
 * CsvReader class implementation
 *******************************************************************************************/

/*******************************************************************************************
 * Purpose : Reads the CSV file and returns a Csv object.
 * Parameters :
 *   - filename: The name of the CSV file to read.
 *   - status: The status of the operation.
 * Returns : A Csv object containing the parsed CSV data.
 *******************************************************************************************/
Csv CsvReader::readCsvFile(const sString& filename, Status& status) {
  Status fileStatus;  // declares the status of the file read operation
  Status csvStatus;   // declares the status of the CSV validation operation

  // reads the file and validates its contents as a CSV
  sString content = FileReader::readFile(filename, fileStatus);

  if (!fileStatus.ok) {
    status = fileStatus;
    return {.lineCount = 0, .isValid = status.ok, .fileName = filename, .data = content};
  }
  // validates the CSV content
  csvStatus = isValidCsv(content);

  // updates the status of the operation
  status.ok = fileStatus.ok && csvStatus.ok;

  // updates the status message
  status.message = fileStatus.message + "\n" + csvStatus.message;

  // counts the number of lines in the CSV content
  size_t lineCount = static_cast<size_t>(std::count(content.begin(), content.end(), '\n'));

  // returns the parsed CSV data
  return {
      .lineCount = lineCount,
      .isValid = status.ok,
      .fileName = filename,
      .data = content,
  };
}

/*******************************************************************************************
 * Purpose: Validates the CSV content.
 * Returns: A Status object indicating whether the CSV is valid or not.
 *
 * Parameters:
 *   content - The CSV content to validate.
 *******************************************************************************************/
Status CsvReader::isValidCsv(const sString& content) {
  // Checks if the CSV content is valid by parsing it line by line.
  std::istringstream in(content);  // creates a string stream from the CSV content
  sString line;                    // holds each line of the CSV content

  size_t lineCount = 0;
  while (std::getline(in, line)) {
    line = line.trim();          // remove leading/trailing whitespace
    if (line.empty()) continue;  // skip blank lines

    lineCount++;

    std::vector<sString> fields;  // holds each field of the CSV line
    std::stringstream sstream(line);
    sString str;
    // Parse the line into fields using a comma as the delimiter
    while (std::getline(sstream, str, ',')) fields.push_back(sString(str).trim());

    // Check if the line has at least two fields and neither is empty
    if (fields.size() < 2 || fields.at(0).empty() || fields.at(1).empty())
      return Status{false, "Error: Invalid CSV file"};
  }

  // Return an error status if the CSV file is empty
  if (lineCount == 0) return Status{false, "Error: no data"};

  // Return success status if the CSV file is valid
  return Status{true, "OK: CSV file is valid"};
}

/*******************************************************************************************
 * Purpose: Parses the CSV content into a DataStore
 *
 * Parameters:
 *   csv - The CSV object containing the data to parse
 *   status - The status object to update with the result of the parse operation
 *
 * Returns:
 *   An optional unique_ptr to the DataStore if the parse is successful, std::nullopt otherwise
 *******************************************************************************************/
std::optional<std::unique_ptr<DataStore>> CsvReader::parseCsv(const Csv& csv, Status& status) {
  // Create a new DataStore with a bucket size based on the number of lines in the CSV
  // The bucket size is set to next prime of twice the number of lines,
  // at least 41 buckets (the next prime after 37)
  auto store = std::make_unique<DataStore>(csv.lineCount * 2);

  // Parse each line of the CSV into a Course object and add it to the DataStore
  std::istringstream input(csv.data);  // Create an input stream from the CSV data
  sString line;                        // Store each line of the CSV

  while (std::getline(input, line)) {  // Read each line of the CSV
    // Parse the line into a Course object
    std::optional<Course*> course = parseCourse(line);

    // If the course is not valid, skip it
    if (course == std::nullopt) continue;

    // add the course, or update it if the code already exists (last one wins)
    if (!store->addCourse(course.value())) {
      // update: course now holds the OLD placeholders, free them and the shell
      for (Course* placeholder : course.value()->prerequisites) delete placeholder;
      delete course.value();
    }
  }
  // create the sorted course list
  store->initSortedList();
  const auto& coursesList = store->getAll();

  // pass 1: check every prerequisite exists, without changing anything
  for (const Course* course : coursesList) {
    for (const Course* prerequisite : course->prerequisites) {
      if (store->get(prerequisite->courseCode) == std::nullopt) {
        status = {false, "Error: Prerequisite course not found: " + prerequisite->courseCode};

        for (const Course* course_to_delete : coursesList) {
          // delete each prerequisite; ~DataStore frees the courses
          for (Course* prerequisite_to_delete : course_to_delete->prerequisites) delete prerequisite_to_delete;
        }
        return std::nullopt;
      }
    }
  }

  // pass 2: replace each placeholder with the real course
  for (const Course* course : coursesList) {
    for (Course*& placeholder : const_cast<Course*>(course)->prerequisites) {
      Course* real = const_cast<Course*>(store->get(placeholder->courseCode).value());
      delete placeholder;
      placeholder = real;
    }
  }
  // If all prerequisites are in the store, set the status to true
  status = {true, "CSV parsed successfully"};
  // Return the store
  return store;
}

/********************************************************************************************
 * Purpose: Parses a raw line into a Course object
 * Returns: A Course object if the line is valid, std::nullopt otherwise
 * Parameters:
 *   - rawline: The raw line to parse
 ********************************************************************************************/
std::optional<Course*> CsvReader::parseCourse(const sString& rawline) {
  sString line = rawline;
  // Remove the trailing carriage return if present
  if (!line.empty() && line.back() == '\r') line.pop_back();

  std::vector<sString> fields;      // create a vector to store the fields
  std::stringstream sstream(line);  // create a stringstream to parse the line
  sString str;                      // create a string to store each field

  while (std::getline(sstream, str, ',')) fields.push_back(sString(str).trim());  // parse the line into fields

  if (fields.size() < 2) return std::nullopt;  // if there are less than 2 fields, return std::nullopt

  std::list<Course*> prerequisites;  // create a list to store the prerequisites

  for (size_t i = 2; i < fields.size();
       ++i) {  // iterate over the fields and add non-empty ones to the prerequisites list
    if (!fields.at(i).empty()) {
      // here we add a parsed prerequisite course  to the list as a placeholder and
      // in the next step we will fill in the details of the prerequisite course
      prerequisites.push_back(new Course(fields.at(i), "", {}));
    }
  }
  // return the parsed course
  return new Course(fields.at(0), fields.at(1), prerequisites);
}

/********************************************************************************************
 * DataController class implementation
 ********************************************************************************************/

/********************************************************************************************
 * Purpose: Loads the CSV data into the DataStore
 * Returns: true if the data was loaded successfully, false otherwise
 ********************************************************************************************/
bool DataController::loadData() {
  Status status;
  // Read the CSV file and validate its contents
  Csv csv{};

  if (!filename.has_value()) {
    std::cerr << "No filename provided" << std::endl;
    return false;
  }

  csv = CsvReader::readCsvFile(*filename, status);
  // Check if the CSV file was read successfully
  if (!status.ok) {
    std::cerr << status.message << std::endl;
    return false;  // keep the previously loaded data (if any)
  } else {
    std::cout << status.message << std::endl;
  }

  // Parse the CSV data into a DataStore
  std::optional<std::unique_ptr<DataStore>> store = CsvReader::parseCsv(csv, status);
  if (status.ok) {
    dataStore = std::move(store.value());  // only now is the old store replaced (and freed)
    std::cout << status.message << std::endl;
    dataLoaded = true;
  } else {
    std::cerr << status.message << std::endl;
    return false;  // keep the previously loaded data (if any)
  }
#ifdef COURSE_DEBUG
  dataStore->debug();
#endif
  return true;
}

/*********************************************************************************************
 * Purpose: Returns the list of courses in the DataStore
 * Returns: The list of courses in the DataStore
 * Parameters:
 *   - none
 *********************************************************************************************/
const std::vector<const Course*>& DataController::getCourses() {
  // create an empty vector if the data is not loaded (static)
  static const std::vector<const Course*> empty;

  // return the empty vector if the data is not loaded
  if (!dataLoaded) {
    // std::cerr << "Data not loaded" << std::endl;
    return empty;
  } else {
    // return the course list from the DataStore
    return dataStore->getAll();
  }
}

/********************************************************************************************
 * Purpose: Finds a course by code in the DataStore
 * Returns: An optional pointer to the course if found, std::nullopt otherwise
 * Parameters:
 *   - code: the course code to search for
 ********************************************************************************************/
std::optional<const Course*> DataController::findCourse(const sString& code) {
  if (!dataLoaded) {
    return std::nullopt;
  }
  // Find the course by code in the DataStore
  return dataStore->get(code);
}

/********************************************************************************************
 * DataStore class implementation
 ********************************************************************************************/

/*********************************************************************************************
 * Destructor: frees the memory used by the hash map buckets
 *
 *********************************************************************************************/
DataStore::~DataStore() {
  for (Node* node : buckets) {
    // free the memory used by the nodes in the bucket
    while (node != nullptr) {
      Node* temp = node;
      node = node->next;
      delete temp->course;  // the store owns its courses
      delete temp;
    }
  }
}

/********************************************************************************************
 * Purpose: Adds a course to the DataStore
 * returns: true if the course was added, false if the course already exists and was updated
 * Parameters:
 *   - course: the course to add
 ********************************************************************************************/
bool DataStore::addCourse(Course* course) {
  size_t index = hash(course->courseCode);  // compute the hash of the course code

  for (Node* node = buckets.at(index); node != nullptr; node = node->next) {
    if (*node->course == *course) {  // existing code: update the stored course in place
      // swap so the store gets the new data and course gets the old data,
      // the stored pointer never changes, so links to it stay valid
      std::swap(node->course->courseName, course->courseName);
      std::swap(node->course->prerequisites, course->prerequisites);
      node->course->removed = false;  // an updated course is active again
      isCourseListCurrent = false;
      return false;  // updated: caller still owns course (now holding the old data)
    }
  }
  // front of the linked list, O(1)
  buckets.at(index) = new Node{course, buckets.at(index)};
  isCourseListCurrent = false;
  return true;
}

/*********************************************************************************************
 * Purpose: Permanently deletes a course (unsafe if other courses reference it)
 * returns:
 *   - void
 * Parameters:
 *   - code: the course code to remove
 *********************************************************************************************/
void DataStore::deleteCourse(const sString& code) {
  // find the course by code and remove it from the hash map
  size_t index = hash(code);       // compute the hash of the course code
  Node* node = buckets.at(index);  // get the node at the hash index
  Node* prev = nullptr;
  while (node != nullptr) {       // traverse the linked list at the hash index
    if (*node->course == code) {  // if the course is found, remove it from the linked list
      if (prev == nullptr) {      // if the course is found at the head of the linked list
        buckets.at(index) = node->next;
      } else {
        prev->next = node->next;
      }
      delete node->course;
      delete node;
      isCourseListCurrent = false;
      return;
    }
    prev = node;        // update the previous node to the current node
    node = node->next;  // move to the next node in the linked list
  }
}

/*
 * Removes a course from the hash map by code (soft delete)
 *
 * Parameters:
 *   - code: the course code to remove
 */
void DataStore::removeCourse(const sString& code) {
  // soft delete: keep the course in memory so prerequisite pointers stay valid
  for (Node* node = buckets.at(hash(code)); node != nullptr; node = node->next) {
    if (*node->course == code && !node->course->removed) {
      node->course->removed = true;  // tombstone; ~DataStore frees it later
      isCourseListCurrent = false;   // rebuild the sorted list without it
      return;
    }
  }
}

/*********************************************************************************************
 * Purpose: Finds a course by code in the hash map
 *
 * Parameters:
 *   - code: the course code to find
 * Returns:
 *   - an optional pointer to the course if found, std::nullopt otherwise
 *********************************************************************************************/
const std::optional<const Course*> DataStore::get(const sString& code) {
  Node* node = buckets.at(hash(code));  // get the node at the hash index
  while (node != nullptr) {
    // if the course is found, return a pointer to it
    // using the equality operator to compare the course code (overloaded)
    if (*node->course == code && !node->course->removed) return node->course;
    node = node->next;  // move to the next node in the linked list
  }
  return std::nullopt;
}

/*********************************************************************************************
 * Purpose: Returns a list of all courses in the hash map sorted as a vector of pointers
 * Returns:
 *   - a vector of pointers to all courses
 *********************************************************************************************/
const std::vector<const Course*>& DataStore::getAll() {
  if (!isCourseListCurrent) {
    initSortedList();
  }
  return coursesList;
}

/*********************************************************************************************
 * Purpose: Creates a sorted list of all courses in the hash map
 *********************************************************************************************/
void DataStore::initSortedList() {
  // update the sorted courses list with all courses from the hash map
  initList();
  // sort the sorted courses list
  sort();
}

/*********************************************************************************************
 * Purpose: Prints the contents of the hash map and sorted list
 *********************************************************************************************/
void DataStore::debug() {
  std::cout << "Hash Map Contents:" << std::endl << std::endl;
  size_t bucketIndex = 0;
  for (Node* node : buckets) {
    if (node == nullptr) {
      std::cout << "[" << bucketIndex << "] ---" << std::endl;  // empty bucket
    }
    while (node != nullptr) {
      std::cout << "[" << bucketIndex << "] " << node->course->courseCode;
      std::cout << (node->next != nullptr ? " -> " : "\n");
      node = node->next;
    }
    bucketIndex++;
  }
  std::cout << std::endl;
  std::cout << "Sorted List Contents:" << std::endl;
  for (const Course* course : coursesList) {
    std::cout << course->courseCode << ", ";
  }
  std::cout << std::endl;
}

/*********************************************************************************************
 * Purpose: Creates a list of all courses in the hash map
 * Parameters:
 *   -
 * returns:
 *   - void
 *********************************************************************************************/
void DataStore::initList() {
  coursesList.clear();  // clear the sorted courses list
  for (Node* node : buckets) {
    while (node != nullptr) {
      if (!node->course->removed) {
        coursesList.push_back(node->course);
      }
      node = node->next;
    }
  }
  isCourseListCurrent = true;
}

/*********************************************************************************************
 * Purpose: Sorts coursesList in place by course code (QuickSort)
 * Returns:
 *   - void
 *********************************************************************************************/
void DataStore::sort() {
  // QuickSort
  if (coursesList.size() > 1) {
    quickSort(coursesList, 0, coursesList.size() - 1);
  }
}

/*********************************************************************************************
 * Purpose: Returns true if number is prime
 * Returns:
 *   - true if number is prime
 *   - false otherwise
 * Parameters:
 *   - number: the number to check for
 *********************************************************************************************/
bool DataStore::isPrime(const size_t number) {
  if (number < 2) return false;
  if (number % 2 == 0) return number == 2;
  for (size_t i = 3; i * i <= number; i += 2)  // odd divisors only
    if (number % i == 0) return false;
  return true;
}

/*********************************************************************************************
 * Purpose: Returns the next prime number greater than number
 * Returns:
 *   - the next prime number greater than number
 * Parameters:
 *   - number: the number to find the next prime for
 *********************************************************************************************/
size_t DataStore::nextPrime(const size_t number) {
  if (number < 2) return 2;
  size_t n = (number + 1) | 1;  // first odd number after number
  while (!isPrime(n)) n += 2;   // advance to the next odd candidate
  return n;
}

/*********************************************************************************************
 * Purpose: Partitions a vector of Course* for the QuickSort algorithm
 * Returns:
 *   - the index of the pivot element
 * Parameters:
 *   - courses: the vector of Course* to partition
 *   - low: the low index of the vector to partition
 *   - high: the high index of the vector to partition
 *********************************************************************************************/
size_t DataStore::partition(std::vector<const Course*>& courses, size_t low, size_t high) {
  // Choose the pivot element
  const Course* pivot = courses.at(high);
  // may wrap when low == 0; the first i++ brings it back to 0
  size_t i = low - 1;

  // Iterate through the vector and swap elements as necessary
  for (size_t j = low; j < high; j++) {
    if (courses.at(j)->courseCode < pivot->courseCode) {
      i++;
      std::swap(courses.at(i), courses.at(j));
    }
  }
  // Swap the pivot element into its correct position
  std::swap(courses.at(i + 1), courses.at(high));
  return i + 1;
}

/*********************************************************************************************
 * Purpose: Sorts a vector of Course* using the QuickSort algorithm
 * Returns:
 *   - void
 * Parameters:
 *   - courses: the vector of Course* to sort
 *   - low: the low index of the vector to sort
 *   - high: the high index of the vector to sort
 *********************************************************************************************/
void DataStore::quickSort(std::vector<const Course*>& courses, size_t low, size_t high) {
  if (low < high) {
    size_t pivot = partition(courses, low, high);
    // Recursively sort the sub-vectors
    if (pivot > low) quickSort(courses, low, pivot - 1);
    quickSort(courses, pivot + 1, high);
  }
}

/*********************************************************************************************
 * Purpose: Computes the hash of a course code
 * Returns:
 *   - the hash value of the course code
 * Parameters:
 *   - code: the course code to hash
 *********************************************************************************************/
size_t DataStore::hash(const sString& code) {
  size_t hash = 0;
  // iterate over each character in the course code
  for (char c : code) {
    // convert the character to lowercase and compute its hash value
    size_t charValue = static_cast<size_t>(std::tolower(static_cast<unsigned char>(c)));
    // update the hash value using the character value
    // bucketsize is used instead of buckets.size() to avoid recomputing the size for each character
    hash = (hash * 31 + charValue) % bucketSize;
  }
  return hash;
}

/*********************************************************************************************
 * DataPresenter class implementation
 *********************************************************************************************/

/*********************************************************************************************
 * Purpose: Displays the course list to the user
 * Returns:
 *   - void
 * Parameters:
 *   - courses: the vector of Course* to display
 *********************************************************************************************/
void DataPresenter::displayCourseList(const std::vector<const Course*>& courses) const {
  if (courses.empty()) {
    std::cout << "No courses available. Try to load course first." << std::endl;
    return;
  }
  std::cout << "Here is a sample schedule:" << std::endl;
  // iterate over each course and display its code and name
  for (const Course* course : courses) {
    std::cout << course->toString() << std::endl;
  }
}

/*********************************************************************************************
 * Purpose: Displays the course details to the user
 * Returns:
 *   - void
 * Parameters:
 *   - course: the course to display details for
 *********************************************************************************************/
void DataPresenter::displayCourseDetails(const Course* course) const {
  std::cout << std::endl;
  std::cout << course->toDetailedString();
}
