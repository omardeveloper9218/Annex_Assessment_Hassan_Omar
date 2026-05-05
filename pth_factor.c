
long pthFactor(long n, long p) {
    long long i;
    long long count = 0;

    long long root = 0;

    // calculate square root of n
    for (i=1; i*i <=n; i++) {
        if (n % i ==0) {
            count++;
            if (count == p) {
                return i;
            }
        }
    }

    root = i - 1;

    // second loop : find larger factors (n/i)
    for (i = root; i>= 1; i--) {
        if (n % i == 0) {
            if (i* i == n) continue;

            count++;
            if (count == p) {
                return n / i;
            }
        }
    }

    return 0;
}

