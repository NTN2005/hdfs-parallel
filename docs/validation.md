# Kiểm chứng tính đúng đắn của chương trình

## 1. Mục tiêu

Kiểm chứng tính nhất quán giữa phiên bản tuần tự
và hai phiên bản song song OpenMP Static, Dynamic.
Đồng thời đối chiếu kết quả với dữ liệu tham chiếu
của bộ HDFS_v1.

## 2. Dữ liệu kiểm thử

| Chỉ số | Kết quả |
|---|---:|
| Tổng số dòng log | 11.175.629 |
| Dòng hợp lệ | 11.175.629 |
| Dòng không hợp lệ | 0 |
| Sự kiện UNKNOWN | 0 |
| Block ID khác nhau | 575.061 |
| Cửa sổ thời gian 300 giây | 465 |
| Loại sự kiện | 29 |

## 3. Kiểm chứng tuần tự và song song

Thực hiện so sánh phiên bản tuần tự với OpenMP
Static và Dynamic sử dụng 4 luồng.

| Bảng kết quả | Static | Dynamic |
|---|---|---|
| events.csv | PASS | PASS |
| levels.csv | PASS | PASS |
| blocks.csv | PASS | PASS |
| windows.csv | PASS | PASS |
| top.csv | PASS | PASS |

## 4. Đối chiếu dữ liệu tham chiếu

| Tiêu chí | Kết quả |
|---|---:|
| missing_from_log | 0 |
| missing_from_matrix | 0 |
| different_block_counts | 0 |

Tần suất của 29 loại sự kiện khớp với ma trận
Event_occurrence_matrix.csv.

## 5. Kết luận

Hai phương án song song cho kết quả thống kê
giống phiên bản tuần tự trên bộ dữ liệu kiểm thử.

Kết quả đối chiếu xác nhận sự nhất quán về tổng
tần suất sự kiện và tổng số lần xuất hiện của
từng Block ID trên dữ liệu tham chiếu.