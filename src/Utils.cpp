// #include <iostream>
// #include <string>
// #include <cstring>
// #include <vector>

// // Utility function to trim whitespace from both ends of a string
// std::string trim(const std::string& str) {
//     size_t first = str.find_first_not_of(' ');
//     if (first == std::string::npos) return ""; // No content
//     size_t last = str.find_last_not_of(' ');
//     return str.substr(first, (last - first + 1));
// }

// // Utility function to split a string by a delimiter
// std::vector<std::string> split(const std::string& str, char delimiter) {
//     std::vector<std::string> tokens;
//     std::stringstream ss(str);
//     std::string token;
//     while (std::getline(ss, token, delimiter)) {
//         tokens.push_back(trim(token));
//     }
//     return tokens;
// }

// // Utility function to format data for sending
// std::string formatData(const std::string& data) {
//     // Example formatting: prepend length of data
//     return std::to_string(data.size()) + ":" + data;
// }