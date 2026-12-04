Clarence Coen T. So

# Debug Mode
<img width="1412" height="531" alt="Screenshot 2026-12-04 220807" src="https://github.com/user-attachments/assets/8a652cc5-c7ed-43cf-97cf-5ed6e7a737d0" />

in Debug mode the average time of x86-64 kernel performs much faster than C kernel, with the above results showing the C kernel needing 6.5477ms/1.6545ms = 3.96x longer for 2^20, 103.8312ms/26.8048ms = 3.87x longer for 2^24, and 6646.7535ms/1700.3970ms = 3.91x longer for 2^30. Showing that the x86-64 is significantly faster than the C kernel


# Release Mode
<img width="1452" height="687" alt="Screenshot 2026-12-04 221001" src="https://github.com/user-attachments/assets/11d294d9-3b84-425c-b77e-2822e58858dc" />
in Release mode, above results of the kernels average times show that there is barely any significant difference important enough to account for, like the time difference in 2^20 being 0.0001 ms or 0.0000001/1.E-7 seconds, just for reference that is 0.00001% of 1 second



### Release Mode (x64)

| n | C (ms) | x86-64 (ms) | C / x86-64 | Correctness |
|---|-------:|------------:|-----------:|:-----------:|
| 2^20 | 1.6623 | 1.6624 | 1.00x | PASS |
| 2^24 | 26.2898 | 26.4081 | 1.00x | PASS |
| 2^30 | 1673.6653 | 1670.2896 | 1.00x | PASS |

### Debug Mode (x64)

| n | C (ms) | x86-64 (ms) | C / x86-64 | Correctness |
|---|-------:|------------:|-----------:|:-----------:|
| 2^20 | 6.5477 | 1.6545 | 3.96x | PASS |
| 2^24 | 103.8312 | 26.8048 | 3.87x | PASS |
| 2^30 | 6646.7535 | 1700.3970 | 3.91x | PASS |

### Debug vs Release (same kernel)

| n | C Debug / C Release | x86-64 Debug / x86-64 Release |
|---|--------------------:|------------------------------:|
| 2^20 | 3.94x | 1.00x |
| 2^24 | 3.95x | 1.02x |
| 2^30 | 3.97x | 1.02x |


The C kernel is much more optimized in release mode, being about 4x faster than when in debug mode, the x86-64 average times barely seem to have any significant change


video: https://www.youtube.com/watch?v=RAdpvXhrEZ0
