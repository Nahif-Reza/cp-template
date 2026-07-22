const int M = 1000000007;
const int N = 1e5 + 10; 

vector<int> fact(N, 1), inv_fact(N, 1);

int binExp(int a, int b) {
    int ans = 1;
    while(b) {
        if(b & 1) {
            ans = (1LL * ans * a) % M;
        } 
        a = (1LL * a * a) % M;
        b >>= 1;
    }
    return ans;
}

int MMI(int a) {
    return binExp(a, M - 2);
}

int nCr(int n, int r) {
    if(n < 0 || n < r || r < 0) {
        return 0;
    }
    return (((1LL * fact[n] * inv_fact[n - r]) % M) * inv_fact[r]) % M;
}

int nPr(int n, int r) {
    if(n < 0 || n < r || r < 0) {
        return 0;
    }
    return (1LL * fact[n] * inv_fact[n - r]) % M;
}

int starsAndBars(int n, int k, int min_per_bin = 0) {
    if (k == 0) return (n == 0 ? 1 : 0);
    int required = k * min_per_bin;
    if (n < required) return 0;
    int n_remaining = n - required;
    return nCr(n_remaining + k - 1, k - 1);
}

void pre_calc() {
    for(int i = 1;i < N;i++) {
        fact[i] = (1LL * fact[i - 1] * i) % M;
    }

    inv_fact[N - 1] = MMI(fact[N - 1]);

    for(int i = N - 2;i >= 0;i--) {
        inv_fact[i] = (1LL * inv_fact[i + 1] * (i + 1)) % M;
    }
}
