// Float转字符串严格验证
#include <cstdio>
#include <cstdint>
#include <cstring>
#include <cmath>
#include <string>
#include <vector>
#include <iostream>
#include <iomanip>

inline int uint_to_str(char* buf, uint32_t value) {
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
        int len = (int)strlen(s);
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
    for (int i = 0; i < len; i++) {
        buf[i] = tmp[len - 1 - i];
    }
    return len;
}

inline int float_to_str(char* buf, double value, int precision = 6) {
    if (value < 0) {
        buf[0] = '-';
        return 1 + float_to_str(buf + 1, -value, precision);
    }
    if (std::isnan(value)) { memcpy(buf, "NaN", 3); return 3; }
    if (std::isinf(value)) { memcpy(buf, "Inf", 3); return 3; }
    
    uint64_t int_part = (uint64_t)value;
    double frac = value - int_part;
    
    int len = uint_to_str(buf, (uint32_t)int_part);
    
    if (precision > 0) {
        buf[len++] = '.';
        static const double pow10_table[] = {10,100,1000,10000,100000,1000000,10000000,100000000,1000000000};
        double mult = pow10_table[precision > 9 ? 8 : precision - 1];
        uint64_t frac_int = (uint64_t)(frac * mult + 0.5);
        
        if (frac_int >= (uint64_t)mult) {
            frac_int = 0;
            int_part++;
            len = uint_to_str(buf, (uint32_t)int_part);
            buf[len++] = '.';
        }
        
        char frac_buf[16];
        int frac_len = uint_to_str(frac_buf, (uint32_t)frac_int);
        
        for (int i = frac_len; i < precision; i++) buf[len++] = '0';
        memcpy(buf + len, frac_buf, frac_len);
        len += frac_len;
        
        // 保持printf行为：不移除尾部零
    }
    return len;
}

int main() {
    char buf1[64], buf2[64];
    int match = 0, total = 0;
    
    printf("=== Float Conversion Verification ===\n\n");
    
    // 测试各种边界值
    std::vector<double> test_vals = {
        0.0, 1.0, -1.0, 100.0, -100.0, 999.0, 12345.0,
        0.1, 0.01, 0.001, 0.0001, 0.000001,
        0.5, 0.25, 0.125, 0.0625,
        0.123456, 0.1234567, 0.12345678,
        0.999999, 0.9999999, 0.99999999,
        1.999999, 9.999999, 99.999999,
        1e-10, 1e-5, 1e10,
        1.5, 2.5, 3.5, 4.5, 5.5, 6.5, 7.5, 8.5, 9.5,
        123.456, 123.4567, 123.45678, 123.456789,
    };
    
    printf("%-20s  %-20s  %-20s  %s\n", "Value", "spef", "printf", "Match");
    printf("%-20s  %-20s  %-20s  %s\n", "-----", "----", "------", "-----");
    
    for (double v : test_vals) {
        for (int prec = 1; prec <= 9; prec++) {
            int len1 = float_to_str(buf1, v, prec);
            buf1[len1] = '\0';
            int len2 = std::snprintf(buf2, sizeof(buf2), "%.*f", prec, v);
            buf2[len2] = '\0';
            
            total++;
            bool ok = (strcmp(buf1, buf2) == 0);
            if (ok) match++;
            
            if (!ok) {
                printf("%-20.10g  %-20s  %-20s  ✗\n", v, buf1, buf2);
            }
        }
    }
    
    // 随机测试
    printf("\n--- Random Tests ---\n");
    srand(42);
    int random_fail = 0;
    for (int i = 0; i < 1000; i++) {
        double v = (rand() % 1000000) / 100.0 + (rand() % 1000) * 0.000001;
        int prec = rand() % 8 + 1;
        
        int len1 = float_to_str(buf1, v, prec);
        buf1[len1] = '\0';
        int len2 = std::snprintf(buf2, sizeof(buf2), "%.*f", prec, v);
        buf2[len2] = '\0';
        
        if (strcmp(buf1, buf2) != 0) {
            printf("✗ %.10g @ prec=%d: spef='%s' printf='%s'\n", v, prec, buf1, buf2);
            random_fail++;
        }
    }
    
    printf("\n=== Result: %d/%d match (random: %d fail) ===\n", match, total, random_fail);
    
    return match == total ? 0 : 1;
}
