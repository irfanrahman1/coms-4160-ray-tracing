#include "write_ppm.h"
#include <fstream>
#include <cassert>
#include <iostream>

bool write_ppm(
  const std::string & filename,
  const std::vector<unsigned char> & data,
  const int width,
  const int height,
  const int num_channels)
{
  ////////////////////////////////////////////////////////////////////////////
  // Replace with your code from computer-graphics-raster-images
  assert(num_channels == 3 || num_channels == 1);

  std::ofstream file(filename);
  if(!file.is_open()) {
      std::cout << "could not open " << filename << std::endl;
      return false;
  }

    if(num_channels == 3) {
        file << "P3" << std::endl;
    }
    else {
        file << "P2" << std::endl;
    }
  file << width << " " << height << std::endl;
  file << 255 << std::endl;

  for(int i = 0; i < height; i++) {
      for(int j = 0; j < width; j++) {
          int index = num_channels * (j + width * i);

          if(num_channels == 3) {
              int r = data[index];
              int g = data[index + 1];
              int b = data[index + 2];
              file << r << " " << g << " " << b << " ";
          }
          else {
              int gray = data[index];
              file << gray << " ";
          }
      }
      file << std::endl;
  }

  file.close();
  return true;
  ////////////////////////////////////////////////////////////////////////////
}
