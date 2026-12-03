#include "bmp.h"

#include <cstdint>
#include <fstream>
#include <string>
#include <vector>

#include "exceptions.h"

namespace {

#pragma pack(push, 1)
struct BitmapFileHeader {
    uint16_t bfType;
    uint32_t bfSize;
    uint16_t bfReserved1;
    uint16_t bfReserved2;
    uint32_t bfOffBits;
};

struct BitmapInfoHeader {
    uint32_t biSize;
    int32_t biWidth;
    int32_t biHeight;
    uint16_t biPlanes;
    uint16_t biBitCount;
    uint32_t biCompression;
    uint32_t biSizeImage;
    int32_t biXPelsPerMeter;
    int32_t biYPelsPerMeter;
    uint32_t biClrUsed;
    uint32_t biClrImportant;
};
#pragma pack(pop)

constexpr uint16_t BMP_SIGNATURE = 0x4D42;
constexpr uint32_t BITMAPINFOHEADER_SIZE = 40;
constexpr uint16_t BMP_24_BITS = 24;
constexpr uint32_t BMP_NO_COMPRESSION = 0;

size_t GetRowPadding(size_t width) {
    size_t row_size = width * 3;
    return (4 - row_size % 4) % 4;
}

template <class T>
void ReadOrThrow(std::ifstream& in, T& value, const std::string& message) {
    in.read(reinterpret_cast<char*>(&value), sizeof(T));
    if (!in) {
        throw FileException(message);
    }
}

template <class T>
void WriteOrThrow(std::ofstream& out, const T& value, const std::string& message) {
    out.write(reinterpret_cast<const char*>(&value), sizeof(T));
    if (!out) {
        throw FileException(message);
    }
}

}  // namespace

Image BmpReader::Read(const std::string& path) {
    std::ifstream in(path, std::ios::binary);
    if (!in.is_open()) {
        throw FileException("Не удалось открыть входной файл: " + path);
    }

    BitmapFileHeader file_header{};
    BitmapInfoHeader info_header{};

    ReadOrThrow(in, file_header, "Не удалось прочитать заголовок BMP-файла");
    ReadOrThrow(in, info_header, "Не удалось прочитать информационный заголовок BMP");

    if (file_header.bfType != BMP_SIGNATURE) {
        throw BmpException("Файл не является BMP: " + path);
    }

    if (info_header.biSize != BITMAPINFOHEADER_SIZE) {
        throw BmpException("Неподдерживаемый формат заголовка BMP (DIB)");
    }

    if (info_header.biBitCount != BMP_24_BITS) {
        throw BmpException("Поддерживаются только 24-битные BMP-файлы");
    }

    if (info_header.biCompression != BMP_NO_COMPRESSION) {
        throw BmpException("Сжатые BMP-файлы не поддерживаются");
    }

    if (info_header.biWidth <= 0 || info_header.biHeight <= 0) {
        throw BmpException("Некорректные размеры изображения BMP");
    }

    const int width = info_header.biWidth;
    const int height = info_header.biHeight;

    Image image(width, height);

    in.seekg(static_cast<std::streamoff>(file_header.bfOffBits), std::ios::beg);
    if (!in) {
        throw FileException("Не удалось перейти к данным пикселей BMP");
    }

    const size_t padding = GetRowPadding(static_cast<size_t>(width));
    std::vector<uint8_t> padding_bytes(padding);

    for (int row = 0; row < height; ++row) {
        int y = height - 1 - row;

        for (int x = 0; x < width; ++x) {
            uint8_t blue = 0;
            uint8_t green = 0;
            uint8_t red = 0;

            ReadOrThrow(in, blue, "Не удалось прочитать данные пикселей BMP");
            ReadOrThrow(in, green, "Не удалось прочитать данные пикселей BMP");
            ReadOrThrow(in, red, "Не удалось прочитать данные пикселей BMP");

            image.PixelAt(x, y) = Pixel{red, green, blue};
        }

        if (padding > 0) {
            in.read(reinterpret_cast<char*>(padding_bytes.data()), static_cast<std::streamsize>(padding));
            if (!in) {
                throw FileException("Не удалось прочитать выравнивание строки BMP");
            }
        }
    }

    return image;
}

void BmpWriter::Write(const std::string& path, const Image& image) {
    std::ofstream out(path, std::ios::binary);
    if (!out.is_open()) {
        throw FileException("Не удалось открыть выходной файл: " + path);
    }

    const size_t width = static_cast<size_t>(image.width);
    const size_t height = static_cast<size_t>(image.height);
    const size_t padding = GetRowPadding(width);
    const size_t row_size = width * 3 + padding;
    const uint32_t pixel_data_size = static_cast<uint32_t>(row_size * height);

    BitmapFileHeader file_header{};
    file_header.bfType = BMP_SIGNATURE;
    file_header.bfSize = static_cast<uint32_t>(
        sizeof(BitmapFileHeader) + sizeof(BitmapInfoHeader) + pixel_data_size
    );
    file_header.bfReserved1 = 0;
    file_header.bfReserved2 = 0;
    file_header.bfOffBits = sizeof(BitmapFileHeader) + sizeof(BitmapInfoHeader);

    BitmapInfoHeader info_header{};
    info_header.biSize = BITMAPINFOHEADER_SIZE;
    info_header.biWidth = static_cast<int32_t>(width);
    info_header.biHeight = static_cast<int32_t>(height);
    info_header.biPlanes = 1;
    info_header.biBitCount = BMP_24_BITS;
    info_header.biCompression = BMP_NO_COMPRESSION;
    info_header.biSizeImage = pixel_data_size;
    info_header.biXPelsPerMeter = 0;
    info_header.biYPelsPerMeter = 0;
    info_header.biClrUsed = 0;
    info_header.biClrImportant = 0;

    WriteOrThrow(out, file_header, "Не удалось записать заголовок BMP-файла");
    WriteOrThrow(out, info_header, "Не удалось записать информационный заголовок BMP");

    std::vector<uint8_t> padding_bytes(padding, 0);

    for (size_t row = 0; row < height; ++row) {
        size_t y = height - 1 - row;

        for (size_t x = 0; x < width; ++x) {
            const Pixel& pixel = image.PixelAt(static_cast<int>(x), static_cast<int>(y));

            uint8_t blue = pixel.b;
            uint8_t green = pixel.g;
            uint8_t red = pixel.r;

            WriteOrThrow(out, blue, "Не удалось записать данные пикселей BMP");
            WriteOrThrow(out, green, "Не удалось записать данные пикселей BMP");
            WriteOrThrow(out, red, "Не удалось записать данные пикселей BMP");
        }

        if (padding > 0) {
            out.write(reinterpret_cast<const char*>(padding_bytes.data()), static_cast<std::streamsize>(padding));
            if (!out) {
                throw FileException("Не удалось записать выравнивание строки BMP");
            }
        }
    }
}