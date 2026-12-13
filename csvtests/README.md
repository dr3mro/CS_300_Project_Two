# ProjectTwo robustness test files

Each file tests one input case. Run them all with `./run_tests.sh path/to/ProjectTwo`.
For each file, the script runs: Load (1), Print list (2), Print course (3) for the file's first code and for CSCI100, then Exit (9).

"Result with current code" is what ProjectTwo.cpp (Dec 12 version) printed when built with ASan + UBSan + the leak checker.
No file caused a crash, memory error, or leak.

## Valid files (should load)

| File | Tests | Expected | Result with current code |
|---|---|---|---|
| 01_valid_original.csv | The ABCU file as given | 8 courses, sorted | Pass |
| 02_valid_crlf.csv | Windows line endings (`\r\n`) | 8 courses | Pass |
| 03_valid_no_trailing_newline.csv | Last line has no newline | 8 courses | Pass |
| 04_valid_blank_lines.csv | Blank lines between and around rows | 8 courses | Pass |
| 05_valid_mixed_case.csv | Codes in mixed case, prerequisites in a different case | 4 courses, sorted alphanumerically | **Loads, but the sort order is wrong**: `CSCI200, Csci101, csci100, math201` (case-sensitive sort) |
| 06_valid_trailing_commas.csv | Extra empty fields `,,,,` | 2 courses, empty fields ignored | Pass |
| 07_valid_duplicate_course.csv | Same code three times, including lowercase | 2 courses, first title kept | Pass ("First Title") |
| 08_valid_self_prereq.csv | Course lists itself as a prerequisite | Loads without hanging | Pass |
| 09_valid_cycle.csv | A needs B, B needs C, C needs A | Loads without hanging | Pass |
| 10_valid_many_prereqs.csv | One course with 8 prerequisites | All 8 printed | Pass |
| 11_valid_duplicate_prereq.csv | Same prerequisite listed 3 times | Loads, no leak | Pass |
| 12_valid_forward_reference.csv | Prerequisite defined later in the file | Loads | Pass |
| 13_valid_long_title.csv | 8,000-character title | Loads | Pass |
| 14_valid_large_1000.csv | 1,000 shuffled courses, random prerequisites | 1000 courses, sorted | Pass |
| 15_valid_already_sorted_5000.csv | 5,000 rows already in order (QuickSort worst case) | Loads quickly, no stack overflow | Pass |

## Invalid files (should show an error, not crash)

| File | Tests | Expected | Result with current code |
|---|---|---|---|
| 20_invalid_missing_prereq.csv | Prerequisite MATH999 doesn't exist | Error naming MATH999 | Pass |
| 21_invalid_empty.csv | 0-byte file | Error | Pass ("no data") |
| 22_invalid_only_blank_lines.csv | Only blank lines and spaces | Error | Pass ("Invalid CSV file") |
| 23_invalid_one_field.csv | A row with only a code | Error | Pass |
| 24_invalid_empty_code.csv | A row with an empty course code | Error | Pass |
| 25_invalid_empty_title.csv | A row with an empty title | Error | Pass |
| 26_invalid_header_row.csv | Header row `Course Number,Course Title,...` | Error or skip the header | Error ("Prerequisite course not found: Prerequisite 1") |
| 30_tricky_tab_separated.csv | Tabs instead of commas | Error | Pass |
| 31_tricky_binary_garbage.csv | 2 KB of random bytes | Error, no crash | Pass |

## Tricky files (real-world formats the program rejects)

| File | Tests | Result with current code | Worth fixing? |
|---|---|---|---|
| 27_tricky_utf8_bom.csv | The ABCU file saved by Excel as "CSV UTF-8" (starts with a byte-order mark) | **Rejected**: the first code becomes `<BOM>MATH201`, so "MATH201 not found" | Yes. Excel adds this by default; strip `\xEF\xBB\xBF` from the start of the data |
| 28_tricky_spaces_around_fields.csv | `CSCI101 , Programming , CSCI100` | **Rejected**: " CSCI100" with a space doesn't match | Optional. Trim spaces from each field |
| 29_tricky_quoted_comma_title.csv | `CSCI100,"Intro, Computer Science"` | **Rejected**: the comma inside the quotes splits the title | Optional. The ABCU file has no quotes |
