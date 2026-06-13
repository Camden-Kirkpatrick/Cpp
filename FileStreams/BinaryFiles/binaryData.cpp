/*
  demonstrates binary file I/O with raw byte access
  works with any fixed-size type (int, float, double, char, etc.)
  reads back raw bytes and groups them by the size of the original type
  readFileAs<T> reconstructs the original values from raw bytes
*/

#include <iostream>
#include <fstream>
#include <vector>
#include <string>

// writes raw bytes to a binary file
// data: pointer to any type of data, size: number of bytes to write
int writeFile(const char* filename, const void* data, size_t size)
{
  std::ofstream f(filename, std::ios::binary);

  if (!f)
  {
    std::cerr << "File couldn't be opened!" << std::endl;
    return -1;
  }

  // cast to char* because write() works byte-by-byte
  f.write((const char*)data, size);

  f.close();
  return 0;
}

// reads all bytes from a binary file into a vector of bytes (unsigned char)
int readFile(const char* filename, std::vector<unsigned char> &readData)
{
  std::ifstream f(filename, std::ios::binary);
  if (!f)
  {
    std::cerr << "File couldn't be opened!" << std::endl;
    return -1;
  }

  // seek to end to find file size, then seek back to beginning
  f.seekg(0, std::ios::end);
  size_t size = f.tellg();
  f.seekg(0);

  readData.resize(size);

  // cast to char* because read() works byte-by-byte
  f.read((char*)readData.data(), size);

  f.close();
  return 0;
}

// reads raw bytes back as T, dividing byte count by sizeof(T) to get element count
template <typename T>
std::vector<T> readFileAs(const char* filename)
{
  std::vector<T> readData;

  std::ifstream f(filename, std::ios::binary);
  if (!f)
  {
    std::cerr << "File couldn't be opened!" << std::endl;
    return {};
  }

  f.seekg(0, std::ios::end);
  size_t size = f.tellg();
  f.seekg(0);

  readData.resize(size / sizeof(T));

  // reinterprets raw bytes as T - only valid if file was written with the same type
  f.read((char*)readData.data(), size);

  f.close();

  return readData;
}



int main()
{
  // write and read work with any generic type

  std::vector<int> data = { 385, 99, 5723, 839, -1 };
  // std::vector<double> data = {3.14159, 45.2829, 9283.293749, -384.934};
  // std::vector<float> data = {7.77f, 29.37f, 190.37f, -27.52f};
  // std::vector<char> data = {'a', '8', '&', ' '};

  // group 4 bytes for 1 int, 8 bytes for a double, 1 byte for a char, etc.
  int spacing = sizeof(data[0]);

  std::cout << "Writing to the file" << std::endl;
  // data.data() gives a raw pointer to the ints, size * sizeof gives total bytes
  if (writeFile("data.bin", data.data(), data.size() * sizeof(data[0])) == -1)
    return -1;
  std::cout << "Wrote to the file successfully" << std::endl;

  // unsigned char so each element holds one raw byte (0-255)
  std::vector<unsigned char> readData;

  std::cout << "\nReading from the file\n"
       << std::endl;
  if (readFile("data.bin", readData) == -1)
    return -1;
  std::cout << "\nRead from the file successfully" << std::endl;
  std::cout << "Raw data from data.bin:" << std::endl;

  // print bytes grouped in sets of 4 (one int = 4 bytes on this system)
  // bytes are in little-endian order: least significant byte first
  // e.g. 385 = 129 + (1 x 256) prints as: 129 1 0 0
  int count = 0;
  for (int i = 0; i < readData.size(); i++)
  {
    for (int j = 0; j < spacing && count < readData.size(); j++)
    {
      // cast to int so cout prints the numeric value, not the character
      std::cout << (int)readData[count] << " ";
      count++;
    }
    std::cout << "    ";
  }
  std::cout << std::endl;

  // read back the data from the file in a readable form, instead of bytes
  // if the data from the file is not of type <T>, this will not work
  std::vector<int> typedData = readFileAs<int>("data.bin");
  if (typedData.empty())
    return -1;

  std::cout << "Original data from the file:\n";

  for (auto e : typedData)
  {
    std::cout << e << " ";
  }

  return 0;
}