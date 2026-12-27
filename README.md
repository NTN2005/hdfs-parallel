# hdfs-parallel

Bài tập lớn học phần Tính toán song song, Nhóm 38 (lớp 174400), Đại học Bách khoa Hà Nội.
Thành viên: Ngô Triệu Nguyên, Sầm Quốc Sư.

- **A1 (bài chung):** tích vô hướng của hai vectơ.
- **A2 (Chủ đề 13):** thống kê log hệ thống trên bộ dữ liệu HDFS_v1: đếm sự kiện, top-k, phân nhóm theo cửa sổ thời gian.

Mỗi bài có bản tuần tự và bản song song viết bằng C++17 và OpenMP.

## Kết quả chính

Đo trên Intel Core i7-1360P (12 nhân, 16 luồng), Windows 11, GCC 14.2.0. Mỗi cấu hình chạy 5 lần, lấy trung vị.

| Bài | Dữ liệu | Tuần tự | Song song tốt nhất | Speedup |
|---|---|---|---|---|
| A1, thời gian tính toán | 10^8 phần tử | 95,5 ms | 35,8 ms (reduction, 16 luồng) | 2,66 |
| A2, thời gian tổng | 11.175.629 dòng | 7,78 s | 4,72 s (static, 12 luồng) | 1,65 |

## Yêu cầu

- GCC 64 bit hỗ trợ C++17 và OpenMP (đã thử với MinGW-W64 14.2.0)
- Python 3.10 trở lên
- Matplotlib, chỉ cần khi vẽ biểu đồ: `python -m pip install matplotlib`

Các lệnh dưới đây chạy trong PowerShell, tại thư mục gốc của kho.

## 1. Biên dịch và kiểm thử

```powershell
python scripts/build.py
```

Lệnh này biên dịch chương trình vào `build/` và chạy toàn bộ kiểm thử. Kết quả đạt khi mọi dòng đều là `PASS` và mã thoát là 0.

## 2. Chạy thử với dữ liệu mẫu

```powershell
.\build\log_stats.exe --input data/sample/demo.log --mode seq
.\build\log_stats.exe --input data/sample/demo.log --mode par --threads 2 --variant static
.\build\log_stats.exe --input data/sample/demo.log --mode par --threads 2 --variant dynamic

.\build\dot_product.exe --size 1000000 --seed 42 --mode seq
.\build\dot_product.exe --size 1000000 --seed 42 --mode par --threads 4 --variant reduction
.\build\dot_product.exe --size 1000000 --seed 42 --mode par --threads 4 --variant local
```

Với `demo.log`, cả ba lần phải cho 5 dòng, trong đó 4 dòng hợp lệ và 1 dòng lỗi.

## 3. Chuẩn bị dữ liệu lớn

Kho không chứa log gốc vì tệp quá lớn (1,58 GB).

1. Tải bộ HDFS_v1 từ Loghub: https://github.com/logpai/loghub
2. Đặt tệp `HDFS.log` vào `data/raw/`.
3. Tạo các tệp 10 nghìn, 100 nghìn và 1 triệu dòng trong `data/generated/`:

```powershell
python scripts/prepare_data.py data/raw/HDFS.log
```

## 4. Kiểm chứng trên log đầy đủ

```powershell
python scripts/verify_full.py my_runs/verified
```

Script chạy bản tuần tự, static và dynamic trên toàn bộ `HDFS.log` rồi so 5 bảng kết quả theo từng byte. Thư mục đích phải chưa tồn tại.

## 5. Đo hiệu năng và vẽ biểu đồ

```powershell
python scripts/benchmark_log.py --out my_runs/log
python scripts/benchmark_log.py --full --out my_runs/full
python scripts/benchmark_dot.py --sizes 1000000 10000000 100000000 --out my_runs/dot
python scripts/plot_results.py my_runs
```

Mỗi thư mục kết quả có `runs.csv` (từng lượt đo), `summary.csv` (trung vị, min, max, speedup, hiệu suất) và `host.txt` (cấu hình máy). Mức 10^8 phần tử cần khoảng 1,6 GB RAM trống.

## Cấu trúc kho

| Thư mục | Nội dung |
|---|---|
| `include/`, `src/` | Mã nguồn C++ |
| `tests/` | Kiểm thử |
| `scripts/` | Biên dịch, chuẩn bị dữ liệu, kiểm chứng, đo, vẽ biểu đồ |
| `data/sample/` | Dữ liệu mẫu nhỏ |
| `results/report_windows/` | Số liệu dùng trong báo cáo |
| `results/team_windows/` | Lần đo bổ sung, kèm biểu đồ |
| `docs/` | Phân tích PCAM và môi trường đo |

## Tài liệu

- [Phân tích PCAM bài A1](docs/PCAM_dot.md)
- [Phân tích PCAM bài A2](docs/PCAM_log.md)
- [Môi trường thực nghiệm](docs/environment.md)
- [Khai báo sử dụng AI](AI_USAGE.md)
- [Đóng góp của từng thành viên](CONTRIBUTIONS.md)

## Nguồn

- Dữ liệu HDFS_v1 của Loghub: dùng cho nghiên cứu và học tập, cần trích dẫn bài báo của bộ dữ liệu.
- Mã nguồn tiếp nhận từ bản tham khảo HDFS13 do ChatGPT tạo, chi tiết trong [AI_USAGE.md](AI_USAGE.md).
