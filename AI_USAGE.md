git status
## Lịch sử
### 1
- Thời gian: 2026-12-09
- Người sử dụng: Ngô Triệu Nguyên
- Công cụ/mô hình: ChatGPT GPT-6.2
- Mục đích: tạo khung repository
- Prompt: Hãy tạo khung repo cho mình để up lên github
- Kết quả: cấu trúc, header, stub, CMake, script chuẩn bị dữ liệu, tài liệu
- Phần đã sử dụng: khung thư mục, header, stub và tài liệu ban đầu của kho
- Chỉnh sửa của nhóm: thay các stub bằng mã tích hợp từ HDFS13, viết lại các tài liệu còn trống
- Kiểm chứng: chạy build.py và verify_full.py trên Windows, tất cả PASS; phân tích race condition trong docs/PCAM_log.md và docs/PCAM_dot.md
- Commit/issue liên quan: 64dd3e1 (initialize project scaffold)

### 2
- Thời gian: 2026-12-19
- Người sử dụng: Ngô Triệu Nguyên
- Công cụ/mô hình: ChatGPT GPT-6.2
- Mục đích: tạo bản tham khảo HDFS13 (mã C++, test, script) và tài liệu hướng dẫn dùng
- Prompt (tóm tắt): tạo bản tham khảo HDFS13 gồm mã C++, test, script và tài liệu hướng dẫn dùng
- Kết quả: bộ HDFS13 và tài liệu hướng dẫn
- Phần đã sử dụng: mã trong src/ và include/ của kho trùng với HDFS13, trừ một dòng ở src/log_seq.cpp; các tệp kiểm thử và script đo cũng tiếp nhận từ HDFS13
- Chỉnh sửa của nhóm: một dòng ở src/log_seq.cpp
- Kiểm chứng: build.py và verify_full.py đều PASS trên Windows; đo hiệu năng trên máy của nhóm
- Commit/issue liên quan: PR #1, PR #2, nhánh a/sequential-io, b/openmp-validation, b/windows-benchmark

### 3
- Thời gian: 2026-12-28
- Người sử dụng: Sầm Quốc Sư
- Công cụ/mô hình: Claude Opus 5.6
- Mục đích: hướng dẫn thao tác Git/GitHub, chạy kiểm thử, đo hiệu năng; soạn tài liệu từ số liệu đo
- Prompt (tóm tắt): hướng dẫn tải code lên GitHub và chạy kiểm thử, kèm tài liệu hướng dẫn
- Kết quả: các lệnh PowerShell/Git; nội dung docs/environment.md, docs/PCAM_log.md, docs/PCAM_dot.md, README.md, AI_USAGE.md, CONTRIBUTIONS.md
- Phần đã sử dụng: các lệnh và nội dung tài liệu nêu trên
- Chỉnh sửa của nhóm: Sầm Quốc Sư sửa lại AI_USAGE.md và CONTRIBUTIONS.md
- Kiểm chứng: Sầm Quốc Sư chạy scripts/build.py trên Windows, tất cả test PASS; chạy scripts/verify_full.py trên HDFS.log, static và dynamic đều PASS cả 5 bảng; số liệu trong tài liệu lấy từ các tệp CSV do Sầm Quốc Sư đo
- Commit/issue liên quan: nhánh b/openmp-validation, b/windows-benchmark

### 4
- Thời gian: 2026-12-28
- Người sử dụng: Sầm Quốc Sư
- Công cụ/mô hình: Claude
- Mục đích: soạn báo cáo Word; đối chiếu báo cáo với yêu cầu và với số liệu trong kho
- Prompt (tóm tắt): soạn báo cáo bài tập lớn cho Chủ đề 13; kiểm tra báo cáo đã đủ yêu cầu của giảng viên chưa
- Kết quả: Bao_cao_Nhom38.docx
- Phần đã sử dụng: nội dung, bảng và biểu đồ trong báo cáo
- Chỉnh sửa của nhóm: Sầm Quốc Sư đo lại số liệu Chương 1 vì lần đo đầu dao động mạnh; báo cáo dùng số liệu của lần đo thứ hai
- Kiểm chứng: số liệu trong báo cáo lấy từ các tệp CSV do nhóm đo, lưu ở results/report_windows
- Commit/issue liên quan: nhánh b/windows-benchmark (results/report_windows)

## Tuyên bố
Nhóm chịu trách nhiệm về tính đúng đắn, bản quyền, số liệu thực nghiệm và mọi nội dung đã nộp.
