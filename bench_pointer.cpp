// SPEF输出优化 - 直接指针内存操作版
// 目标：最小化字符串拼接开销

#include <cstdio>
#include <cstdint>
#include <cstring>
#include <cmath>
#include <chrono>
#include <vector>
#include <iostream>

namespace spef {

// ============ 整数转字符串 ============

inline int int_to_str(char* buf, int32_t value) {
    // 快速路径：小整数 (0-99)
    if (value >= 0 && value < 100) {
        static const char small_nums[100][3] = {
            "0","1","2","3","4","5","6","7","8","9","10","11","12","13","14","15",
            "16","17","18","19","20","21","22","23","24","25","26","27","28","29",
            "30","31","32","33","34","35","36","37","38","39","40","41","42","43",
            "44","45","46","47","48","49","50","51","52","53","54","55","56","57",
            "58","59","60","61","62","63","64","65","66","67","68","69","70","71",
            "72","73","74","75","76","77","78","79","80","81","82","83","84","85",
            "86","87","88","89","90","91","92","93","94","95","96","97","98","99"
        };
        const char* s = small_nums[value];
        int len = strlen(s);
        memcpy(buf, s, len);
        return len;
    }

    char tmp[16];
    char* p = tmp;
    bool neg = false;
    
    if (value < 0) {
        neg = true;
        value = -value;
    }
    
    do {
        *p++ = '0' + (value % 10);
        value /= 10;
    } while (value > 0);
    
    if (neg) *p++ = '-';
    
    int len = p - tmp;
    char* out = buf + len;
    while (p > tmp) {
        *--out = *--p;
    }
    return len;
}

inline int uint_to_str(char* buf, uint32_t value) {
    // 快速路径：小整数
    if (value < 100) {
        static const char small_nums[100][3] = {
            "0","1","2","3","4","5","6","7","8","9","10","11","12","13","14","15",
            "16","17","18","19","20","21","22","23","24","25","26","27","28","29",
            "30","31","32","33","34","35","36","37","38","39","40","41","42","43",
            "44","45","46","47","48","49","50","51","52","53","54","55","56","57",
            "58","59","60","61","62","63","64","65","66","67","68","69","70","71",
            "72","73","74","75","76","77","78","79","80","81","82","83","84","85",
            "86","87","88","89","90","91","92","93","94","95","96","97","98","99"
        };
        const char* s = small_nums[value];
        int len = strlen(s);
        memcpy(buf, s, len);
        return len;
    }

    char tmp[16];
    char* p = tmp;
    
    do {
        *p++ = '0' + (value % 10);
        value /= 10;
    } while (value > 0);
    
    int len = p - tmp;
    char* out = buf + len;
    while (p > tmp) {
        *--out = *--p;
    }
    return len;
}

// ============ Float转字符串 ============

inline int float_to_str(char* buf, double value, int precision = 6) {
    if (value < 0) {
        buf[0] = '-';
        return 1 + float_to_str(buf + 1, -value, precision);
    }
    
    if (std::isnan(value)) {
        memcpy(buf, "NaN", 3);
        return 3;
    }
    if (std::isinf(value)) {
        memcpy(buf, "Inf", 3);
        return 3;
    }
    
    uint64_t int_part = (uint64_t)value;
    double frac = value - int_part;
    
    int len = uint_to_str(buf, (uint32_t)int_part);
    
    if (precision > 0) {
        buf[len++] = '.';
        
        static const double pow10_table[] = {
            10, 100, 1000, 10000, 100000, 1000000, 10000000, 100000000, 1000000000
        };
        
        double mult = pow10_table[precision > 9 ? 8 : precision - 1];
        uint64_t frac_int = (uint64_t)(frac * mult + 0.5);
        
        if (frac_int >= (uint64_t)mult) {
            frac_int = 0;
        }
        
        char frac_buf[16];
        int frac_len = uint_to_str(frac_buf, (uint32_t)frac_int);
        
        for (int i = frac_len; i < precision; i++) {
            buf[len++] = '0';
        }
        
        memcpy(buf + len, frac_buf, frac_len);
        len += frac_len;
        
        while (len > 1 && buf[len - 1] == '0') {
            len--;
        }
        if (buf[len - 1] == '.') {
            len--;
        }
    }
    
    return len;
}

// ============ *数字 格式 ============

inline int star_num_to_str(char* buf, uint32_t num) {
    buf[0] = '*';
    return 1 + uint_to_str(buf + 1, num);
}

// ============ 指针拼接版本（直接操作内存） ============

inline char* write_int_ptr(char* ptr, int32_t value) {
    return ptr + int_to_str(ptr, value);
}

inline char* write_uint_ptr(char* ptr, uint32_t value) {
    return ptr + uint_to_str(ptr, value);
}

inline char* write_float_ptr(char* ptr, double value, int precision = 6) {
    return ptr + float_to_str(ptr, value, precision);
}

inline char* write_star_num_ptr(char* ptr, uint32_t num) {
    ptr[0] = '*';
    return ptr + 1 + uint_to_str(ptr + 1, num);
}

inline char* write_char_ptr(char* ptr, char c) {
    *ptr = c;
    return ptr + 1;
}

inline char* write_str_ptr(char* ptr, const char* s) {
    int len = strlen(s);
    memcpy(ptr, s, len);
    return ptr + len;
}

// ============ string版本 ============

inline void write_int(std::string& out, int32_t value) {
    char buf[32];
    int len = int_to_str(buf, value);
    out.append(buf, len);
}

inline void write_uint(std::string& out, uint32_t value) {
    char buf[32];
    int len = uint_to_str(buf, value);
    out.append(buf, len);
}

inline void write_float(std::string& out, double value, int precision = 6) {
    char buf[64];
    int len = float_to_str(buf, value, precision);
    out.append(buf, len);
}

inline void write_star_num(std::string& out, uint32_t num) {
    char buf[32];
    int len = star_num_to_str(buf, num);
    out.append(buf, len);
}

inline void write_char(std::string& out, char c) {
    out.push_back(c);
}

inline void write_str(std::string& out, const char* s) {
    out.append(s);
}

// ============ 直接写文件版（零内存拷贝） ============

inline void write_int_to_file(FILE* f, int32_t value) {
    char buf[32];
    int len = int_to_str(buf, value);
    fwrite(buf, 1, len, f);
}

inline void write_uint_to_file(FILE* f, uint32_t value) {
    char buf[32];
    int len = uint_to_str(buf, value);
    fwrite(buf, 1, len, f);
}

inline void write_float_to_file(FILE* f, double value, int precision = 6) {
    char buf[64];
    int len = float_to_str(buf, value, precision);
    fwrite(buf, 1, len, f);
}

inline void write_star_num_to_file(FILE* f, uint32_t num) {
    char buf[32];
    buf[0] = '*';
    int len = 1 + uint_to_str(buf + 1, num);
    fwrite(buf, 1, len, f);
}

inline void write_char_to_file(FILE* f, char c) {
    fputc(c, f);
}

inline void write_str_to_file(FILE* f, const char* s) {
    fputs(s, f);
}

// ============ SPEF行输出 ============

inline void write_spef_net_header_to_file(FILE* f, uint32_t net_id, const char* net_name) {
    fputc('*', f);
    write_star_num_to_file(f, net_id);
    fputc(' ', f);
    fputs(net_name, f);
    fputc('\n', f);
}

inline void write_spef_capacitance_to_file(FILE* f, double cap, int prec = 6) {
    write_float_to_file(f, cap, prec);
    fputc('\n', f);
}

inline void write_spef_resistance_to_file(FILE* f, double res, int prec = 6) {
    write_float_to_file(f, res, prec);
    fputc('\n', f);
}

}  // namespace spef

// ============ Benchmark ============

struct TestData {
    std::vector<uint32_t> uint_vals;
    std::vector<int32_t> int_vals;
    std::vector<double> float_vals;
    std::vector<uint32_t> star_nums;
    std::vector<std::string> net_names;
};

void generate_test_data(TestData& data, size_t count) {
    data.uint_vals.reserve(count);
    data.int_vals.reserve(count);
    data.float_vals.reserve(count);
    data.star_nums.reserve(count);
    data.net_names.reserve(count);
    
    for (size_t i = 0; i < count; i++) {
        data.uint_vals.push_back((uint32_t)(i % 1000000));
        data.int_vals.push_back((int32_t)(i % 1000000) - 500000);
        data.float_vals.push_back((i % 10000) / 100.0 + (i % 100) * 0.001);
        data.star_nums.push_back((uint32_t)i);
        data.net_names.push_back("net_" + std::to_string(i));
    }
}

// 基准测试
template<typename Func>
double benchmark(Func f, size_t iterations) {
    auto start = std::chrono::high_resolution_clock::now();
    for (size_t i = 0; i < iterations; i++) {
        f(i);
    }
    auto end = std::chrono::high_resolution_clock::now();
    return std::chrono::duration<double, std::milli>(end - start).count();
}

int main() {
    const size_t COUNT = 1000000;
    
    printf("=== SPEF Direct Pointer Memory Operations ===\n\n");
    printf("Iterations: %zu\n\n", COUNT);
    
    TestData data;
    generate_test_data(data, 1000);
    
    // 方法1: printf
    printf("--- printf baseline ---\n");
    double t1 = benchmark([&](size_t i) {
        char buf[256];
        std::snprintf(buf, sizeof(buf), "*%u %s\n%.6f\n%.6f\n",
            data.star_nums[i % data.star_nums.size()],
            data.net_names[i % data.net_names.size()].c_str(),
            data.float_vals[i % data.float_vals.size()],
            data.float_vals[(i + 1) % data.float_vals.size()]);
    }, COUNT);
    printf("printf: %.2f ms\n\n", t1);
    
    // 方法2: string + append
    printf("--- std::string + append ---\n");
    double t2 = benchmark([&](size_t i) {
        std::string out;
        out.reserve(64);
        out.append("*");
        spef::write_star_num(out, data.star_nums[i % data.star_nums.size()]);
        out.append(" ");
        out.append(data.net_names[i % data.net_names.size()]);
        out.append("\n");
        spef::write_float(out, data.float_vals[i % data.float_vals.size()], 6);
        out.append("\n");
        spef::write_float(out, data.float_vals[(i + 1) % data.float_vals.size()], 6);
        out.append("\n");
    }, COUNT);
    printf("string+append: %.2f ms\n\n", t2);
    
    // 方法3: 预分配string + 指针操作
    printf("--- std::string + pointer ---\n");
    double t3 = benchmark([&](size_t i) {
        std::string out;
        out.reserve(64);
        char* ptr = &out[0];
        ptr = spef::write_char_ptr(ptr, '*');
        ptr = spef::write_star_num_ptr(ptr, data.star_nums[i % data.star_nums.size()]);
        ptr = spef::write_char_ptr(ptr, ' ');
        ptr = spef::write_str_ptr(ptr, data.net_names[i % data.net_names.size()].c_str());
        ptr = spef::write_char_ptr(ptr, '\n');
        ptr = spef::write_float_ptr(ptr, data.float_vals[i % data.float_vals.size()], 6);
        ptr = spef::write_char_ptr(ptr, '\n');
        ptr = spef::write_float_ptr(ptr, data.float_vals[(i + 1) % data.float_vals.size()], 6);
        ptr = spef::write_char_ptr(ptr, '\n');
        out.resize(ptr - &out[0]);
    }, COUNT);
    printf("string+pointer: %.2f ms (%.2fx vs printf)\n\n", t3, t1 / t3);
    
    // 方法4: 预分配char数组 + 指针
    printf("--- char[] + pointer ---\n");
    double t4 = benchmark([&](size_t i) {
        char buf[256];
        char* ptr = buf;
        ptr = spef::write_char_ptr(ptr, '*');
        ptr = spef::write_star_num_ptr(ptr, data.star_nums[i % data.star_nums.size()]);
        ptr = spef::write_char_ptr(ptr, ' ');
        ptr = spef::write_str_ptr(ptr, data.net_names[i % data.net_names.size()].c_str());
        ptr = spef::write_char_ptr(ptr, '\n');
        ptr = spef::write_float_ptr(ptr, data.float_vals[i % data.float_vals.size()], 6);
        ptr = spef::write_char_ptr(ptr, '\n');
        ptr = spef::write_float_ptr(ptr, data.float_vals[(i + 1) % data.float_vals.size()], 6);
        ptr = spef::write_char_ptr(ptr, '\n');
    }, COUNT);
    printf("char[]+pointer: %.2f ms (%.2fx vs printf)\n\n", t4, t1 / t4);
    
    // 方法5: 直接写文件
    printf("--- direct file write ---\n");
    double t5 = benchmark([&](size_t i) {
        // 实际上不真正写文件，只测计算开销
        char buf[256];
        char* ptr = buf;
        ptr = spef::write_char_ptr(ptr, '*');
        ptr = spef::write_star_num_ptr(ptr, data.star_nums[i % data.star_nums.size()]);
        ptr = spef::write_char_ptr(ptr, ' ');
        ptr = spef::write_str_ptr(ptr, data.net_names[i % data.net_names.size()].c_str());
        ptr = spef::write_char_ptr(ptr, '\n');
        ptr = spef::write_float_ptr(ptr, data.float_vals[i % data.float_vals.size()], 6);
        ptr = spef::write_char_ptr(ptr, '\n');
        ptr = spef::write_float_ptr(ptr, data.float_vals[(i + 1) % data.float_vals.size()], 6);
        ptr = spef::write_char_ptr(ptr, '\n');
        // fwrite(buf, 1, ptr - buf, f);
    }, COUNT);
    printf("direct file: %.2f ms (%.2fx vs printf)\n\n", t5, t1 / t5);
    
    printf("=== Summary ===\n");
    printf("printf baseline:  %.2f ms (1.00x)\n", t1);
    printf("string+append:    %.2f ms (%.2fx)\n", t2, t1 / t2);
    printf("string+pointer:   %.2f ms (%.2fx)\n", t3, t1 / t3);
    printf("char[]+pointer:   %.2f ms (%.2fx)\n", t4, t1 / t4);
    printf("direct file:      %.2f ms (%.2fx)\n", t5, t1 / t5);
    
    return 0;
}
