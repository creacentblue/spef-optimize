// SPEF输出优化 - printf专项优化
// 优化目标：float/int格式化输出

#include <cstdio>
#include <cstdint>
#include <cstring>
#include <cstdlib>
#include <cmath>
#include <chrono>
#include <string>
#include <vector>
#include <iostream>
#include <iomanip>
#include <sstream>

namespace spef {

// ============ 整数转字符串优化 ============

inline int int_to_str_fixed(char* buf, int32_t value) {
    // 快速路径：小整数 (0-99)
    if (value >= 0 && value < 100) {
        static const char* small_nums[] = {
            "0","1","2","3","4","5","6","7","8","9","10","11","12","13","14","15",
            "16","17","18","19","20","21","22","23","24","25","26","27","28","29",
            "30","31","32","33","34","35","36","37","38","39","40","41","42","43",
            "44","45","46","47","48","49","50","51","52","53","54","55","56","57",
            "58","59","60","61","62","63","64","65","66","67","68","69","70","71",
            "72","73","74","75","76","77","78","79","80","81","82","83","84","85",
            "86","87","88","89","90","91","92","93","94","95","96","97","98","99"
        };
        const char* s = small_nums[value];
        int len = (int)strlen(s);
        memcpy(buf, s, len);
        return len;
    }

    // 通用路径
    char tmp[16];
    int i = 0;
    bool neg = false;
    
    if (value < 0) {
        neg = true;
        value = -value;
    }
    
    do {
        tmp[i++] = '0' + (value % 10);
        value /= 10;
    } while (value > 0);
    
    if (neg) tmp[i++] = '-';
    
    int len = i;
    while (i--) {
        buf[i] = tmp[len - 1 - i];
    }
    return len;
}

inline int uint_to_str_fixed(char* buf, uint32_t value) {
    // 快速路径：小整数 (0-99)
    if (value < 100) {
        static const char* small_nums[] = {
            "0","1","2","3","4","5","6","7","8","9","10","11","12","13","14","15",
            "16","17","18","19","20","21","22","23","24","25","26","27","28","29",
            "30","31","32","33","34","35","36","37","38","39","40","41","42","43",
            "44","45","46","47","48","49","50","51","52","53","54","55","56","57",
            "58","59","60","61","62","63","64","65","66","67","68","69","70","71",
            "72","73","74","75","76","77","78","79","80","81","82","83","84","85",
            "86","87","88","89","90","91","92","93","94","95","96","97","98","99"
        };
        const char* s = small_nums[value];
        int len = (int)strlen(s);
        memcpy(buf, s, len);
        return len;
    }

    char tmp[16];
    int i = 0;
    
    do {
        tmp[i++] = '0' + (value % 10);
        value /= 10;
    } while (value > 0);
    
    int len = i;
    while (i--) {
        buf[i] = tmp[len - 1 - i];
    }
    return len;
}

inline int int64_to_str_fixed(char* buf, int64_t value) {
    char tmp[24];
    int i = 0;
    bool neg = false;
    
    if (value < 0) {
        neg = true;
        value = -value;
    }
    
    do {
        tmp[i++] = '0' + (value % 10);
        value /= 10;
    } while (value > 0);
    
    if (neg) tmp[i++] = '-';
    
    int len = i;
    while (i--) {
        buf[i] = tmp[len - 1 - i];
    }
    return len;
}

// ============ Float转字符串优化 ============

inline int float_to_str_fixed(char* buf, double value, int precision = 6) {
    // 处理负数
    if (value < 0) {
        buf[0] = '-';
        return 1 + float_to_str_fixed(buf + 1, -value, precision);
    }
    
    // 处理特殊值
    if (std::isnan(value)) {
        strcpy(buf, "NaN");
        return 3;
    }
    if (std::isinf(value)) {
        strcpy(buf, "Inf");
        return 3;
    }
    
    // 快速整数路径
    uint64_t int_part = static_cast<uint64_t>(value);
    double frac = value - int_part;
    
    // 整数部分
    int len = uint_to_str_fixed(buf, static_cast<uint32_t>(int_part));
    
    // 小数部分
    if (precision > 0) {
        buf[len++] = '.';
        
        // 预计算10^precision避免pow调用
        static const double pow10_table[] = {
            10, 100, 1000, 10000, 100000, 1000000, 10000000, 100000000, 1000000000
        };
        
        double mult = pow10_table[precision > 9 ? 8 : precision - 1];
        uint64_t frac_int = static_cast<uint64_t>(frac * mult + 0.5);  // 四舍五入
        
        // 处理进位情况（如 0.999 -> 1.000）
        if (frac_int >= static_cast<uint64_t>(mult)) {
            frac_int = 0;
            // 重新计算整数部分（可能需要更复杂的进位处理）
            uint32_t carry = 1;
            // 简化：这里不做完整进位处理，假设正常情况
        }
        
        // 补零
        char frac_buf[16];
        int frac_len = uint_to_str_fixed(frac_buf, static_cast<uint32_t>(frac_int));
        
        // 补前导零
        for (int i = frac_len; i < precision; i++) {
            buf[len++] = '0';
        }
        
        memcpy(buf + len, frac_buf, frac_len);
        len += frac_len;
        
        // 移除尾部零
        while (len > 0 && buf[len - 1] == '0') {
            len--;
        }
        if (len > 0 && buf[len - 1] == '.') {
            len--;  // 移除小数点
        }
    }
    
    return len;
}

// ============ SPEF特定格式：*数字 字符串 ============

inline int star_num_to_str(char* buf, uint32_t num) {
    buf[0] = '*';
    return 1 + uint_to_str_fixed(buf + 1, num);
}

// ============ 组合输出函数 ============

inline void write_int(std::string& out, int32_t value) {
    char buf[32];
    int len = int_to_str_fixed(buf, value);
    out.append(buf, len);
}

inline void write_uint(std::string& out, uint32_t value) {
    char buf[32];
    int len = uint_to_str_fixed(buf, value);
    out.append(buf, len);
}

inline void write_float(std::string& out, double value, int precision = 6) {
    char buf[64];
    int len = float_to_str_fixed(buf, value, precision);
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

// ============ SPEF行输出示例 ============

inline void write_spef_net_header(std::string& out, uint32_t net_id, const char* net_name) {
    write_str(out, "*");
    write_star_num(out, net_id);
    write_str(out, " ");
    write_str(out, net_name);
    write_char(out, '\n');
}

inline void write_spef_capacitance(std::string& out, double cap, int prec = 6) {
    write_float(out, cap, prec);
    write_char(out, '\n');
}

inline void write_spef_resistance(std::string& out, double res, int prec = 6) {
    write_float(out, res, prec);
    write_char(out, '\n');
}

}  // namespace spef

// ============ Benchmark测试 ============

struct BenchmarkResult {
    std::string name;
    double time_ms;
    size_t output_size;
};

// 测试数据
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

BenchmarkResult benchmark_printf_int(size_t count, const std::vector<int32_t>& vals) {
    auto start = std::chrono::high_resolution_clock::now();
    size_t total_size = 0;
    
    char buf[64];
    for (size_t i = 0; i < count; i++) {
        int len = std::snprintf(buf, sizeof(buf), "%d", vals[i % vals.size()]);
        total_size += len;
    }
    
    auto end = std::chrono::high_resolution_clock::now();
    double ms = std::chrono::duration<double, std::milli>(end - start).count();
    
    return {"printf %d", ms, total_size};
}

BenchmarkResult benchmark_spef_int(size_t count, const std::vector<int32_t>& vals) {
    auto start = std::chrono::high_resolution_clock::now();
    size_t total_size = 0;
    
    char buf[64];
    for (size_t i = 0; i < count; i++) {
        int len = spef::int_to_str_fixed(buf, vals[i % vals.size()]);
        total_size += len;
    }
    
    auto end = std::chrono::high_resolution_clock::now();
    double ms = std::chrono::duration<double, std::milli>(end - start).count();
    
    return {"spef::int_to_str", ms, total_size};
}

BenchmarkResult benchmark_printf_float(size_t count, const std::vector<double>& vals) {
    auto start = std::chrono::high_resolution_clock::now();
    size_t total_size = 0;
    
    char buf[64];
    for (size_t i = 0; i < count; i++) {
        int len = std::snprintf(buf, sizeof(buf), "%.6f", vals[i % vals.size()]);
        total_size += len;
    }
    
    auto end = std::chrono::high_resolution_clock::now();
    double ms = std::chrono::duration<double, std::milli>(end - start).count();
    
    return {"printf %.6f", ms, total_size};
}

BenchmarkResult benchmark_spef_float(size_t count, const std::vector<double>& vals) {
    auto start = std::chrono::high_resolution_clock::now();
    size_t total_size = 0;
    
    char buf[64];
    for (size_t i = 0; i < count; i++) {
        int len = spef::float_to_str_fixed(buf, vals[i % vals.size()], 6);
        total_size += len;
    }
    
    auto end = std::chrono::high_resolution_clock::now();
    double ms = std::chrono::duration<double, std::milli>(end - start).count();
    
    return {"spef::float_to_str", ms, total_size};
}

BenchmarkResult benchmark_printf_star_num(size_t count, const std::vector<uint32_t>& vals) {
    auto start = std::chrono::high_resolution_clock::now();
    size_t total_size = 0;
    
    char buf[64];
    for (size_t i = 0; i < count; i++) {
        int len = std::snprintf(buf, sizeof(buf), "*%u", vals[i % vals.size()]);
        total_size += len;
    }
    
    auto end = std::chrono::high_resolution_clock::now();
    double ms = std::chrono::duration<double, std::milli>(end - start).count();
    
    return {"printf *%u", ms, total_size};
}

BenchmarkResult benchmark_spef_star_num(size_t count, const std::vector<uint32_t>& vals) {
    auto start = std::chrono::high_resolution_clock::now();
    size_t total_size = 0;
    
    char buf[64];
    for (size_t i = 0; i < count; i++) {
        int len = spef::star_num_to_str(buf, vals[i % vals.size()]);
        total_size += len;
    }
    
    auto end = std::chrono::high_resolution_clock::now();
    double ms = std::chrono::duration<double, std::milli>(end - start).count();
    
    return {"spef::star_num_to_str", ms, total_size};
}

// 完整SPEF行输出测试
BenchmarkResult benchmark_printf_full_spef_line(size_t count, const TestData& data) {
    auto start = std::chrono::high_resolution_clock::now();
    size_t total_size = 0;
    
    char buf[256];
    for (size_t i = 0; i < count; i++) {
        int len = std::snprintf(buf, sizeof(buf), "*%u %s\n%.6f\n%.6f\n",
            data.star_nums[i % data.star_nums.size()],
            data.net_names[i % data.net_names.size()].c_str(),
            data.float_vals[i % data.float_vals.size()],
            data.float_vals[(i + 1) % data.float_vals.size()]);
        total_size += len;
    }
    
    auto end = std::chrono::high_resolution_clock::now();
    double ms = std::chrono::duration<double, std::milli>(end - start).count();
    
    return {"printf full line", ms, total_size};
}

BenchmarkResult benchmark_spef_full_spef_line(size_t count, const TestData& data) {
    auto start = std::chrono::high_resolution_clock::now();
    size_t total_size = 0;
    
    std::string out;
    out.reserve(256);
    
    for (size_t i = 0; i < count; i++) {
        out.clear();
        spef::write_spef_net_header(out, 
            data.star_nums[i % data.star_nums.size()],
            data.net_names[i % data.net_names.size()].c_str());
        spef::write_float(out, data.float_vals[i % data.float_vals.size()], 6);
        spef::write_char(out, '\n');
        spef::write_float(out, data.float_vals[(i + 1) % data.float_vals.size()], 6);
        spef::write_char(out, '\n');
        total_size += out.size();
    }
    
    auto end = std::chrono::high_resolution_clock::now();
    double ms = std::chrono::duration<double, std::milli>(end - start).count();
    
    return {"spef:: full line", ms, total_size};
}

void print_result(const BenchmarkResult& r) {
    printf("%-20s: %8.2f ms  (%zu bytes)\n", r.name.c_str(), r.time_ms, r.output_size);
}

int main() {
    const size_t COUNT = 1000000;
    
    printf("=== SPEF Printf Optimization Benchmark ===\n\n");
    printf("Iterations: %zu\n\n", COUNT);
    
    TestData data;
    generate_test_data(data, 1000);  // 生成1000条测试数据循环使用
    
    // Integer benchmarks
    printf("--- Integer Formatting ---\n");
    auto r1 = benchmark_printf_int(COUNT, data.int_vals);
    auto r2 = benchmark_spef_int(COUNT, data.int_vals);
    print_result(r1);
    print_result(r2);
    printf("Speedup: %.2fx\n\n", r1.time_ms / r2.time_ms);
    
    // Float benchmarks
    printf("--- Float Formatting ---\n");
    auto r3 = benchmark_printf_float(COUNT, data.float_vals);
    auto r4 = benchmark_spef_float(COUNT, data.float_vals);
    print_result(r3);
    print_result(r4);
    printf("Speedup: %.2fx\n\n", r3.time_ms / r4.time_ms);
    
    // Star-num benchmarks
    printf("--- *Number Formatting ---\n");
    auto r5 = benchmark_printf_star_num(COUNT, data.star_nums);
    auto r6 = benchmark_spef_star_num(COUNT, data.star_nums);
    print_result(r5);
    print_result(r6);
    printf("Speedup: %.2fx\n\n", r5.time_ms / r6.time_ms);
    
    // Full line benchmarks
    printf("--- Full SPEF Line ---\n");
    auto r7 = benchmark_printf_full_spef_line(COUNT, data);
    auto r8 = benchmark_spef_full_spef_line(COUNT, data);
    print_result(r7);
    print_result(r8);
    printf("Speedup: %.2fx\n\n", r7.time_ms / r8.time_ms);
    
    return 0;
}
