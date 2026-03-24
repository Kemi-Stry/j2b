#include <Nlohmann/json.hpp>
#include <fstream>
#include <iostream>

int main(int argc, char **argv) {
  if (argc < 3) {
    std::cout << "write path to json and format in arguments\n";
    return 1;
  }

  std::string input_name = argv[1];
  std::string output_format = argv[2];
  std::string output_name = input_name.substr(0, input_name.length() - 5);
  std::vector<std::uint8_t> output_bytes;

  std::ifstream input(argv[1]);
  nlohmann::json json;

  try {
    json = nlohmann::json::parse(input);
  } catch (const std::exception &e) {
    std::cerr << "JSON parse error: " << e.what() << "\n";
    return 1;
  }

  if (output_format == "bjdata") {
    output_name.append(".bjdata");
    output_bytes = nlohmann::json::to_bjdata(json);
  } else if (output_format == "bson") {
    output_name.append(".bson");
    output_bytes = nlohmann::json::to_bson(json);
  } else if (output_format == "cbor") {
    output_name.append(".cbor");
    output_bytes = nlohmann::json::to_cbor(json);
  } else if (output_format == "ubjson") {
    output_name.append(".ubjson");
    output_bytes = nlohmann::json::to_ubjson(json);
  } else {
    std::cout << "Invalid output format (use: bjdata, bson, cbor, ubjson)";
    return -1;
  }

  std::ofstream output_file(output_name, std::ios::binary);

  if (!output_file) {
    std::cerr << "Cannot create output file\n";
    return 1;
  }

  output_file.write(reinterpret_cast<const char *>(output_bytes.data()), output_bytes.size());
}
