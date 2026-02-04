#include <cstdio>
#include <cstring>
#include <cstdint>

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
        printf("  small_nums[%u] = '%s' (len=%lu)\n", value, s, strlen(s));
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
    printf("  tmp content: ");
    for (int i = 0; i < len; i++) printf("%c", tmp[i]);
    printf("\n");
    char* out = buf + len;
    printf("  before reverse: out=buf+%d, p=%ld, tmp[0]='%c'\n", len, p - tmp, tmp[0]);
    while (p > tmp) {
        p--;
        printf("    copying *p='%c' to --out\n", *p);
        *--out = *p;
    }
    printf("  after reverse: buf='%s'\n", buf);
    return len;
}

int main() {
    char buf[64];
    
    printf("Testing uint_to_str(100):\n");
    int len = uint_to_str(buf, 100);
    printf("  result: '%s' (len=%d)\n\n", buf, len);
    
    printf("Testing uint_to_str(12345):\n");
    len = uint_to_str(buf, 12345);
    printf("  result: '%s' (len=%d)\n", buf, len);
    
    return 0;
}
