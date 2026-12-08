/*
 * Author: Amr Osman <amr.osman@snhu.edu>
 * Date: 2026-12-07
 * SNHU CS300 - 7-1 Submit Project Two
 */

#include <algorithm>   // std::transform, std::tolower
#include <cctype>      // std::tolower
#include <filesystem>  // std::filesystem::path
#include <fstream>     // std::ifstream
#include <functional>  // std::function
#include <iostream>    // std::cout, std::endl
#include <iterator>    // std::back_inserter
#include <limits>      // std::numeric_limits
#include <list>        // std::list
#include <memory>      // std::unique_ptr
#include <optional>    // std::optional
#include <sstream>     // std::stringstream
#include <string>      // std::string
#include <vector>      // std::vector

/*
 * Represents the status of an operation, including whether it was successful and a message.
 */
struct Status {
  bool ok{false};
  std::string message{};
};

/**
 * Represents a CSV file with line count, validity, and loaded status.
 */
struct Csv {
  size_t lineCount{};
  bool isValid{false};
  std::string fileName{};
  std::string data{};
};

/**
 * Represents a course with a course code, name, and prerequisites.
 * @param courseCode The course code of the course.
 * @param courseName The name of the course.
 * @param prerequisites The prerequisites of the course.
 */

struct Course {
  Course(std::string courseCode, std::string courseName, std::list<Course> prerequisites)
      : courseCode(courseCode), courseName(courseName), prerequisites(prerequisites) {}
  Course() = delete;
  Course(const Course&) = default;
  Course(Course&&) = default;
  Course& operator=(const Course&) = default;
  Course& operator=(Course&&) = default;
  std::string courseCode;
  std::string courseName;
  std::list<Course> prerequisites;
};

/*
 * Represents a menu item with an ID, display text, and action.
 *
 */

struct MenuItem {
  MenuItem() = delete;
  MenuItem(const MenuItem&) = default;
  MenuItem(MenuItem&&) = default;
  MenuItem& operator=(const MenuItem&) = default;
  MenuItem& operator=(MenuItem&&) = default;
  MenuItem(size_t _id, const std::string& _displayText, std::function<void()> _action)
      : id(_id), displayText(_displayText), action(_action) {}
  size_t id;
  std::string displayText;
  std::function<void()> action;
};

/*
 * Data Presentation class
 */
class DataPresenter {
 public:
  void displayCourseList(const std::vector<Course>& courses);
  void displayCourseDetails(const Course& course);
};

/**
 * Represents a data store for storing and retrieving course data.
 * it's simply a hash map of course codes to course names.
 */
class DataStore {
  struct Node {
    Course course;
    Node* next;
  };

 public:
  DataStore(size_t bucketSize) : bucketSize(bucketSize) { buckets.resize(bucketSize); }
  DataStore() = delete;
  DataStore(const DataStore&) = delete;
  DataStore(DataStore&&) = delete;
  DataStore& operator=(const DataStore&) = delete;
  DataStore& operator=(DataStore&&) = delete;
  ~DataStore();

  void addCourse(const Course& course);
  void removeCourse(const std::string& code);

  std::optional<Course> findCourse(const std::string& code);
  std::vector<Course> getCourseList();
  std::vector<Course> getCourseListSorted();

 private:
  std::string toLower(const std::string& string);
  size_t bucketSize;
  size_t hash(const std::string& code);
  std::vector<Node*> buckets;
};

/*
 * FileReader class
 */
class FileReader {
 public:
  static Status isValidFile(const std::string& filename);
  static std::string readFile(const std::string& filename, Status& status);
};

/*
 * csv file reader
 */
class CsvReader {
 public:
  static Csv readCsvFile(const std::string& filename, Status& status);
  static Status isValidCsv(const std::string& content);

  static std::optional<std::shared_ptr<DataStore>> parseCsv(const Csv& content, Status& status);
  static std::optional<Course> parseCourse(const std::string& rawline);
};

/* *****************************************************************************************
 * DataController class
 *******************************************************************************************/
class DataController {
 public:
  DataController(const std::string& filename) : filename(filename) {}
  void loadData();
  std::vector<Course> getCourses();
  std::optional<Course> findCourse(const std::string& code);

 private:
  std::shared_ptr<DataStore> dataStore;
  const std::string filename;
  bool dataLoaded = false;
};

/**
 * Displays the menu to the user.
 */
class Menu {
 public:
  void initialize(std::vector<MenuItem>& _menuItems);
  void runMenu();
  void stop();

 private:
  void showMenu();
  bool running = true;
  std::vector<MenuItem>* menuItems = nullptr;
};

/**
 * Manages the user interface.
 */

class App;
class UIController {
 public:
  UIController() = default;
  void initialize(App* app);
  int run();
  void requestExit();

 private:
  std::unique_ptr<Menu> menu;
  std::vector<MenuItem> menuItems;
};

/*
 *
 *
 */
class App {
  friend class UIController;

 public:
  App(const std::string& filename) : filename(filename) {}
  int run();  // this is the main entry point

 private:
  void actionLoadData();
  void actionPrintCourseList();
  void actionPrintCourse();
  void actionExit();

 private:
  const std::string filename;
  std::unique_ptr<UIController> uIController;
  std::unique_ptr<DataController> dataController;
  std::unique_ptr<DataPresenter> dataPresenter;
};

/*
 *
 */
int main(int argc, char* argv[]) {
  // Check if the user requested help
  if (argc == 2 && (std::string(argv[1]) == "-h" || std::string(argv[1]) == "--help")) {
    // Print usage message and exit with success
    std::cout << "Usage: " << argv[0] << " <filename>" << std::endl;
    return 0;
  }

  // Check command line arguments, user should provide a csv file as an argument
  if (argc != 2) {
    // If no filename is provided, print usage message and exit with error
    std::cerr << "Error: No filename provided" << std::endl;
    std::cerr << "Usage: " << argv[0] << " <filename>" << std::endl;
    return 1;  // Exit with error if no filename is provided
  }

  // assign the filename from the command line argument
  std::string filename = argv[1];

  // Check if the file exists and is a regular file
  Status fileStatus = FileReader::isValidFile(filename);
  if (!fileStatus.ok) {
    // If the file does not exist or is not a regular file,
    // print error message and exit with error
    std::cerr << fileStatus.message << std::endl;
    return 1;
  }

  std::unique_ptr<App> app = std::make_unique<App>(filename);
  int status = app->run();
  return status;
}

/*
 * IMPLEMENTATION
 */
/*********************************************************** */
/*
 * Menu class
 */
void Menu::initialize(std::vector<MenuItem>& _menuItems) { menuItems = &_menuItems; }

void Menu::showMenu() {
  std::cout << std::endl << "Welcome to the course planner." << std::endl;
  for (const MenuItem& item : *menuItems) {
    std::cout << item.id << ". " << item.displayText << std::endl;
  }
  std::cout << std::endl;
}

/*
 * Runs the menu loop, showing the menu and handling user input.
 */
void Menu::runMenu() {
  bool validChoice = false;
  if (!menuItems || menuItems->empty()) {
    std::cerr << "Menu is empty." << std::endl;
    return;
  }

  std::string line;
  while (running) {
    showMenu();
    std::cout << "What would you like to do? ";
    if (!std::getline(std::cin, line)) break;

    std::stringstream iss(line);
    size_t choice;
    char extra;
    if (!(iss >> choice) || (iss >> extra)) {
      std::cout << "Invalid input, enter a number.\n";
      continue;
    }
    for (MenuItem& item : *menuItems) {
      if (item.id == choice) {
        validChoice = true;
        item.action();
        break;
      } else {
        validChoice = false;
      }
    }
    if (!validChoice) {
      std::cerr << choice << " is not a valid option." << std::endl;
    }
  }
}

void Menu::stop() { running = false; }

/******************************************************************************************
 * App class
 ***************************************************************************************** */
int App::run() {
  // create the data controller and UI controller
  dataController = std::make_unique<DataController>(filename);
  uIController = std::make_unique<UIController>();
  dataPresenter = std::make_unique<DataPresenter>();

  // initialize the  UI controller
  uIController->initialize(this);

  // run the UI controller loop
  uIController->run();

  return 0;
}

void App::actionLoadData() {
  std::cout << "Loading data...\n";
  dataController->loadData();
}
void App::actionPrintCourseList() {
  std::cout << "Here is a sample schedule:" << std::endl;
  dataPresenter->displayCourseList(dataController->getCourses());
}
void App::actionPrintCourse() {
  std::string code;
  std::cout << "What course do you want to know about? ";
  std::cin >> code;
  std::optional<Course> course = dataController->findCourse(code);
  if (course) {
    dataPresenter->displayCourseDetails(*course);
  } else {
    std::cout << "Course not found.\n";
  }
  std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}
void App::actionExit() {
  std::cout << "Thank you for using the course planner!" << std::endl;
  uIController->requestExit();
}

/*****************************************************************************************
 * UIController class
 ******************************************************************************************/
void UIController::initialize(App* app) {
  MenuItem menuItem1 = MenuItem(1, "Load Data Structure.", std::bind(&App::actionLoadData, app));
  MenuItem menuItem2 = MenuItem(2, "Print Course List.", std::bind(&App::actionPrintCourseList, app));
  MenuItem menuItem3 = MenuItem(3, "Print Course.", std::bind(&App::actionPrintCourse, app));
  MenuItem menuItem4 = MenuItem(9, "Exit.", std::bind(&App::actionExit, app));

  menuItems.push_back(menuItem1);
  menuItems.push_back(menuItem2);
  menuItems.push_back(menuItem3);
  menuItems.push_back(menuItem4);

  menu = std::make_unique<Menu>();
  menu->initialize(menuItems);
}

int UIController::run() {
  menu->runMenu();

  return 0;
}

void UIController::requestExit() { menu->stop(); }

/*
 *  FileReader class implementation
 */
Status FileReader::isValidFile(const std::string& filename) {
  Status status;

  std::filesystem::path path = std::filesystem::path(filename);
  if (std::filesystem::exists(path) && std::filesystem::is_regular_file(path)) {
    status = {true, "File is valid."};
  } else {
    status = {false, "Error: File not found."};
  }
  return status;
}

std::string FileReader::readFile(const std::string& filename, Status& status) {
  status = isValidFile(filename);
  if (!status.ok) {
    return std::string();
  }
  std::stringstream ss;
  std::string line;
  std::ifstream file(filename);
  while (std::getline(file, line)) {
    ss << line << std::endl;
  }
  status = {true, "File read successfully"};
  return ss.str();
}

/*
 * CsvReader class implementation
 */
Csv CsvReader::readCsvFile(const std::string& filename, Status& status) {
  Status fileStatus;
  Status csvStatus;
  std::string content = FileReader::readFile(filename, fileStatus);
  csvStatus = isValidCsv(content);
  status.ok = fileStatus.ok && csvStatus.ok;
  status.message = fileStatus.message + "\n" + csvStatus.message;
  size_t lineCount = static_cast<size_t>(std::count(content.begin(), content.end(), '\n'));
  return {
      .lineCount = lineCount,
      .isValid = status.ok,
      .fileName = filename,
      .data = content,
  };
}

Status CsvReader::isValidCsv(const std::string& content) {
  std::istringstream in(content);
  std::string line;

  while (std::getline(in, line)) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line.empty()) continue;  // skip blank lines

    std::vector<std::string> f;
    std::stringstream ss(line);
    std::string s;
    while (std::getline(ss, s, ',')) f.push_back(s);

    if (f.size() < 2 || f[0].empty() || f[1].empty()) return Status{false, "Error: Invalid CSV file"};
  }
  return Status{true, "CSV file is valid"};
}

std::optional<std::shared_ptr<DataStore>> CsvReader::parseCsv(const Csv& csv, Status& status) {
  std::shared_ptr<DataStore> store = std::make_shared<DataStore>(std::max(csv.lineCount, size_t(1)));

  std::istringstream in(csv.data);
  std::string line;
  while (std::getline(in, line)) {
    std::optional<Course> course = parseCourse(line);
    if (course != std::nullopt && store->findCourse(course->courseCode) == std::nullopt) {
      store->addCourse(course.value());
    }
  }
  for (const auto& course : store->getCourseList()) {
    for (const auto& prerequisite : course.prerequisites) {
      if (prerequisite.courseCode != "" && store->findCourse(prerequisite.courseCode) == std::nullopt) {
        status.ok = false;
        status.message = "Error: Prerequisite course not found";
        return std::nullopt;
      }
    }
  }
  status.ok = true;
  status.message = "CSV parsed successfully";

  return store;
}

std::optional<Course> CsvReader::parseCourse(const std::string& rawline) {
  std::string line = rawline;
  if (!line.empty() && line.back() == '\r') line.pop_back();
  std::vector<std::string> f;
  std::stringstream ss(line);
  std::string s;
  while (std::getline(ss, s, ',')) f.push_back(s);
  if (f.size() < 2) return std::nullopt;
  std::list<Course> prerequisites;
  for (size_t i = 2; i < f.size(); ++i) {
    if (!f[i].empty()) prerequisites.push_back(Course{f[i], "", {}});
  }
  return Course{f[0], f[1], prerequisites};
}

/*
 * DataController class implementation
 */

void DataController::loadData() {
  Status status;
  // Read the CSV file and validate its contents
  Csv csv{};

  csv = CsvReader::readCsvFile(filename, status);

  if (!status.ok) {
    std::cerr << status.message << std::endl;
    dataLoaded = false;
    return;
  } else {
    std::cout << status.message << std::endl;
    dataLoaded = true;
  }

  std::optional<std::shared_ptr<DataStore>> store = CsvReader::parseCsv(csv, status);
  if (status.ok) {
    dataStore = store.value();
    std::cout << status.message << std::endl;
    dataLoaded = true;
  } else {
    std::cerr << status.message << std::endl;
    dataLoaded = false;
    return;
  }
}

std::vector<Course> DataController::getCourses() {
  if (!dataLoaded) {
    std::cerr << "Data not loaded" << std::endl;
    return {};
  } else {
    return dataStore->getCourseListSorted();
  }
}

std::optional<Course> DataController::findCourse(const std::string& code) {
  if (!dataLoaded) {
    std::cerr << "Data not loaded" << std::endl;
    return std::nullopt;
  }
  return dataStore->findCourse(code);
}

/*
 * DataStore class implementation
 */

DataStore::~DataStore() {
  for (Node* node : buckets) {
    while (node != nullptr) {
      Node* temp = node;
      node = node->next;
      delete temp;
    }
  }
}

void DataStore::addCourse(const Course& course) {
  size_t index = hash(course.courseCode);

  Node* node = buckets.at(index);

  while (node != nullptr) {
    if (toLower(node->course.courseCode) == toLower(course.courseCode)) {
      node->course = course;
      return;
    }
    node = node->next;
  }
  buckets.at(index) = new Node{course, buckets.at(index)};
}
void DataStore::removeCourse(const std::string& code) {
  size_t index = hash(code);
  Node* node = buckets.at(index);
  Node* prev = nullptr;
  while (node != nullptr) {
    if (toLower(node->course.courseCode) == toLower(code)) {
      if (prev == nullptr) {
        buckets.at(index) = node->next;
      } else {
        prev->next = node->next;
      }
      delete node;
      return;
    }
    prev = node;
    node = node->next;
  }
}

std::string DataStore::toLower(const std::string& string) {
  std::string lower;
  std::transform(string.begin(), string.end(), std::back_inserter(lower), ::tolower);
  return lower;
}

std::optional<Course> DataStore::findCourse(const std::string& code) {
  Node* node = buckets.at(hash(code));
  while (node != nullptr) {
    if (toLower(node->course.courseCode) == toLower(code)) return node->course;
    node = node->next;
  }
  return std::nullopt;
}
std::vector<Course> DataStore::getCourseList() {
  std::vector<Course> courses;
  for (Node* node : buckets) {
    while (node != nullptr) {
      courses.push_back(node->course);
      node = node->next;
    }
  }
  return courses;
}

std::vector<Course> DataStore::getCourseListSorted() {
  std::vector<Course> courses = getCourseList();
  std::sort(courses.begin(), courses.end(),
            [](const Course& a, const Course& b) { return a.courseCode < b.courseCode; });
  return courses;
}

size_t DataStore::hash(const std::string& code) {
  size_t hash = 0;
  for (char c : code) {
    size_t charValue = static_cast<size_t>(std::tolower(static_cast<unsigned char>(c)));
    hash = (hash * 31 + charValue) % bucketSize;
  }
  return hash;
}

/*
 * DataPresenter class implementation
 */

void DataPresenter::displayCourseList(const std::vector<Course>& courses) {
  if (courses.empty()) {
    std::cout << "No courses available. Try to load course first." << std::endl;
    return;
  }
  for (const Course& course : courses) {
    std::cout << course.courseCode << " - " << course.courseName << std::endl;
  }
}

void DataPresenter::displayCourseDetails(const Course& course) {
  std::cout << course.courseCode << " - " << course.courseName << std::endl;
  std::cout << "Prerequisites: ";
  if (course.prerequisites.empty()) {
    std::cout << "None";
  } else {
    for (const Course& prereq : course.prerequisites) {
      std::cout << prereq.courseCode << " ";
    }
  }
  std::cout << std::endl;
}
