#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_K 20
#define MOD 1000000007

long long power(long long base, long long exp) {
    long long res = 1;
    base %= MOD;
    while (exp > 0) {
        if (exp % 2 == 1) res = (res * base) % MOD;
        base = (base * base) % MOD;
        exp /= 2;
    }
    return res;
}

long long modInverse(long long n) {
    return power(n, MOD - 2);
}

// Skips forward to the actual start of a JSON value after the key.
char* find_value_start(char* json_str, const char* key) {
    char* pos = strstr(json_str, key);
    if (!pos) return NULL;
    pos += strlen(key);
    while (*pos && (isspace(*pos) || *pos == ':' || *pos == '"')) {
        pos++;
    }
    return pos;
}

int parse_int_value(char* json_str, const char* key) {
    char* pos = find_value_start(json_str, key);
    if (!pos) return -1;
    return atoi(pos);
}

void parse_root_value(char* json_str, int index, char* base_str, char* value_str) {
    char key_buffer[16];
    sprintf(key_buffer, "\"%d\"", index);

    char* root_pos = strstr(json_str, key_buffer);
    if (!root_pos) return;

    // Parse base
    char* base_val_start = find_value_start(root_pos, "\"base\"");
    if (base_val_start) {
        char* end = base_val_start;
        while (*end && isdigit(*end)) end++;
        strncpy(base_str, base_val_start, end - base_val_start);
        base_str[end - base_val_start] = '\0';
    }

    // Parse value
    char* value_val_start = find_value_start(root_pos, "\"value\"");
    if (value_val_start) {
        char* end = value_val_start;
        while (*end && isalnum(*end)) end++;
        strncpy(value_str, value_val_start, end - value_val_start);
        value_str[end - value_val_start] = '\0';
    }
}

long long string_to_long_mod(const char* val_str, int base) {
    long long result = 0;
    for (int i = 0; val_str[i] != '\0'; i++) {
        int digit;
        if (isdigit(val_str[i])) {
            digit = val_str[i] - '0';
        } else {
            digit = tolower(val_str[i]) - 'a' + 10;
        }
        result = (result * base + digit) % MOD;
    }
    return result;
}

void solve() {
    char buffer[10000] = {0};
    fread(buffer, 1, 9999, stdin);

    int k = parse_int_value(buffer, "\"k\"");
    if (k <= 0 || k > MAX_K) {
        fprintf(stderr, "Invalid k value. Parser failed to find k.\n");
        return;
    }
    
    long long M[MAX_K][MAX_K + 1] = {0};
    long long y_values[MAX_K];

    for (int i = 1; i <= k; i++) {
        char base_str[10] = {0};
        char value_str[100] = {0};
        parse_root_value(buffer, i, base_str, value_str);
        
        int base = atoi(base_str);
        y_values[i-1] = string_to_long_mod(value_str, base);
    }
    
    for (int i = 0; i < k; i++) {
        long long x = i + 1;
        long long current_x_power = 1;
        for (int j = 0; j < k; j++) {
            M[i][j] = current_x_power;
            current_x_power = (current_x_power * x) % MOD;
        }
        M[i][k] = y_values[i];
    }
    
    for (int i = 0; i < k; i++) {
        int pivot_row = i;
        while (pivot_row < k && M[pivot_row][i] == 0) {
            pivot_row++;
        }
        if (pivot_row == k) continue;

        for (int j = i; j <= k; j++) {
            long long temp = M[i][j];
            M[i][j] = M[pivot_row][j];
            M[pivot_row][j] = temp;
        }

        long long inv = modInverse(M[i][i]);
        for (int j = i; j <= k; j++) {
            M[i][j] = (M[i][j] * inv) % MOD;
        }

        for (int row = 0; row < k; row++) {
            if (row != i) {
                long long factor = M[row][i];
                for (int col = i; col <= k; col++) {
                    M[row][col] = (M[row][col] - factor * M[i][col]) % MOD;
                    if (M[row][col] < 0) M[row][col] += MOD;
                }
            }
        }
    }
    
    printf("Polynomial coefficients (c_m, c_{m-1}, ..., c_0):\n");
    long long coefficients[MAX_K];
    for(int i = 0; i < k; i++) {
        coefficients[i] = M[i][k];
    }

    for (int i = k - 1; i >= 0; i--) {
        long long val = coefficients[i];
        if (val > MOD / 2) {
            val = val - MOD;
        }
        printf("%lld ", val);
    }
    printf("\n");
}

int main() {
    solve();
    return 0;
}