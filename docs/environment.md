# Môi trường thực nghiệm

Đo ngày 28/12/2026 trên máy của Sầm Quốc Sư. Số liệu gốc: `results/team_windows/`. Số liệu dùng trong báo cáo nằm ở `results/report_windows/` (log và full đo ngày 26/12/2026, dot đo ngày 28/12/2026).

## Phần cứng

| Thành phần | Cấu hình |
|---|---|
| CPU | 13th Gen Intel Core i7-1360P |
| Số nhân / số luồng | 12 nhân (4 P-core + 8 E-core) / 16 luồng logic |
| RAM khả dụng | 15,6 GB |
| GPU | Không sử dụng |

## Phần mềm

| Thành phần | Phiên bản |
|---|---|
| Hệ điều hành | Windows 11 Home Single Language, 10.0.26300 |
| Trình biên dịch | g++ 14.2.0 (MinGW-W64 x86_64-ucrt-posix-seh) |
| Cờ biên dịch | `-std=c++17 -O3 -Wall -Wextra -fopenmp` (theo `scripts/build.py`) |
| OpenMP | 4.5 (`_OPENMP=201511`), libgomp đi kèm GCC 14.2.0 |
| Python | 3.13.5 (64 bit) |
| matplotlib | 3.10.7 |

## Dữ liệu và cách đo

| Bộ đo | Kích thước | Số luồng | Số lượt đo |
|---|---|---|---|
| `log` (A2) | 10.000; 100.000; 1.000.000 dòng | 1, 2, 4, 8, 12, 16 | 195 |
| `dot` (A1) | 100.000; 1.000.000; 10.000.000 phần tử | 1, 2, 4, 8, 12, 16 | 195 |
| `full` (A2) | 11.175.629 dòng (HDFS.log, 1.577.982.906 byte) | 4 | 15 |

- Mỗi cấu hình chạy làm nóng 1 lần (không tính), sau đó đo 5 lần.
- Giá trị báo cáo là trung vị; kèm giá trị nhỏ nhất và lớn nhất trong `summary.csv`.
- Speedup = thời gian trung vị tuần tự / thời gian trung vị song song.
- Hiệu suất (%) = 100 × speedup / số luồng.

## Lệnh chạy lại

```powershell
python scripts/build.py
python scripts/benchmark_log.py --out my_runs/log
python scripts/benchmark_dot.py --out my_runs/dot
python scripts/benchmark_log.py --full --threads 4 --out my_runs/full
python scripts/plot_results.py my_runs
```

## Hạn chế

- CPU có hai loại nhân (P-core và E-core) với tốc độ khác nhau, luồng không được gắn cố định vào nhân. Hiệu suất vì vậy có thể thấp hơn máy có các nhân giống nhau.
- Bộ 10.000 dòng chỉ chạy vài mili giây và dao động mạnh (tuần tự: 6,3–17,3 ms), không dùng để kết luận về hiệu năng.
