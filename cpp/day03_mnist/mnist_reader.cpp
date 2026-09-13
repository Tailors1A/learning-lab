#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <cstdint>

// TODO 1: 实现 readBigEndian32
uint32_t readBigEndian32(const unsigned char* p) {
    // 提示：(p[0]<<24) | (p[1]<<16) | (p[2]<<8) | p[3]
    return(uint32_t(p[3]) |(uint32_t(p[2])) << 8 | (uint32_t(p[1]) << 16) | (uint32_t(p[0]) << 24));
}

int main() {
    // ---- 读图片 ----
    std::ifstream imgFile("data/train-images-idx3-ubyte", std::ios::binary);
    if (!imgFile) { std::cerr << "打不开图片文件" << std::endl; return 1; }

    unsigned char header[16];
    imgFile.read(reinterpret_cast<char*>(header), 16);

    // TODO 2: 从头里解析出 magic、numImages、rows、cols
    uint32_t magic = readBigEndian32(header);        // 这里是示例，你要把 4 个都写出来
    uint32_t numImages = readBigEndian32(header + 4);
    uint32_t rows = readBigEndian32(header + 8);
    uint32_t cols = readBigEndian32(header + 12);

    std::cout << "magic=" << magic
          << ", numImages=" << numImages
          << ", rows=" << rows
          << ", cols=" << cols << std::endl;
    // 然后打印它们，确认 magic==2051, numImages==60000, rows==28, cols==28

    int numPixels = 28 * 28;

    // ---- 读第 1 张图的像素 ----
    std::vector<unsigned char> image(numPixels);
    imgFile.read(reinterpret_cast<char*>(image.data()), numPixels);

    const std::string ramp = " .:-=+*#%@";
    //                            ↑空格     ↑最密(@)
    for (uint32_t r = 0; r < rows; r++) {         // 28 行
        for (uint32_t c = 0; c < cols; c++) {     // 28 列
            unsigned char px = image[r * cols + c];   // 第 r 行第 c 列的像素
            int idx = px * 10 / 256;                   // TODO: 把 0~255 映射到 0~9
            std::cout << ramp[idx];
        }
        std::cout << "\n";                   // 每打完一行换行
    }
    

    // ---- 读标签 ----
    std::ifstream lblFile("data/train-labels-idx1-ubyte", std::ios::binary);
    // TODO 3: 先跳过前 8 字节头，再读 1 个标签字节
    unsigned char label[9];
    lblFile.read(reinterpret_cast<char*>(label), 9);
    int label1 = label[8];
    // ---- 验证 ----
    // TODO 4: 打印"第1张图的标签是 X"（答案应该是 5）
    std::cout << label1 << std::endl;
    return 0;
}