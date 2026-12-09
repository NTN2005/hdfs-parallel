# HDFS Parallel – Lập trình tính toán song song
Khung đồ án hai thành viên: A1 tích vô hướng, A2 thống kê log HDFS_v1. **Chưa triển khai thuật toán.** Các stub báo TODO; test hiện được đánh dấu skipped, không phải đã pass.
## Build (Ubuntu/WSL)
```bash
sudo apt install git build-essential cmake python3
bash scripts/build.sh
```
## Dữ liệu
Xem [data/README.md](data/README.md). Sau khi tải và giải nén:
```bash
python3 scripts/prepare_data.py data/raw/HDFS.log
```
## Làm việc nhóm
- [Phân công](CONTRIBUTIONS.md)
- [Quy trình GitHub](docs/GITHUB.md)
- [Hợp đồng module và CLI dự kiến](docs/CONTRACT.md)
- [Khai báo AI](AI_USAGE.md)
## Checklist nộp
- [ ] PCAM A1 và A2; phiên bản tuần tự/song song
- [ ] Kiểm thử và dữ liệu mẫu
- [ ] Script build, benchmark, biểu đồ
- [ ] Ít nhất 3 kích thước, 5 lần/cấu hình, median và độ phân tán
- [ ] Speedup, efficiency, môi trường và số liệu CSV thật
- [ ] Báo cáo PDF/Word, slide, nguồn và giấy phép
- [ ] AI_USAGE, CONTRIBUTIONS, lịch sử commit từng người
## Nguồn
Loghub: https://github.com/logpai/loghub ; kiểm tra giấy phép dữ liệu trước khi sử dụng. Không có dữ liệu HDFS gốc trong khung này.
