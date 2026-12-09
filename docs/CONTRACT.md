# Hợp đồng module
- Một dòng log là một sự kiện; dòng lỗi đếm riêng. Block trùng trong cùng dòng chỉ đếm một lần. Block ID không phải session người dùng.
- timestamp: giây, thống nhất cách chuyển đổi ngày giờ (UTC quy ước); window > 0, khóa cửa sổ là timestamp/window.
- event_id: template ID; không khớp UNKNOWN. Thống nhất bộ template trước khi đo.
- Top-k sau merge, hòa điểm theo ID tăng dần.
- dot: hai vector cùng kích thước, p > 0; vector rỗng trả 0; kiểm thử sai số số thực.
- CLI dự kiến: log_stats --input PATH --mode seq|par --threads P --window 300 --top-k 10; dot_product --size N --mode seq|par --threads P --seed 42. Chưa triển khai.
- Đo total, compute, init, I/O; thống nhất ranh giới đo. Mỗi cấu hình >=5 lần, >=3 kích thước; efficiency = speedup/p. CSV chỉ chứa số liệu thật.
