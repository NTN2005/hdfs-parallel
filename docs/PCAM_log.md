# PCAM – A2 (thống kê log HDFS)

Mã nguồn: `src/log_par.cpp`, `src/stats.cpp`. Số liệu: `results/team_windows/`.

Tài liệu này dùng lần đo ngày 28/12/2026. Báo cáo dùng lần đo ngày 26/12/2026 trên cùng loại máy (`results/report_windows/`), có đủ các mức luồng trên file đầy đủ. Hai lần đo chênh nhau về thời gian tuyệt đối nhưng cho speedup gần nhau: với static 4 luồng là 1,57 và 1,52.

## 1. Partitioning – Phân rã

- Phân rã theo dữ liệu. Tác vụ nhỏ nhất là xử lý một dòng log: phân tích dòng rồi cập nhật bộ đếm.
- Các dòng độc lập với nhau nên có thể xử lý theo thứ tự bất kỳ.
- File được đọc tuần tự theo từng lô để không phải nạp toàn bộ 1,6 GB vào RAM.

## 2. Communication – Giao tiếp

- Khi xử lý một lô, các luồng chỉ đọc chung dữ liệu của lô và không trao đổi kết quả với nhau.
- Mỗi lô mở một vùng `omp parallel`. Các luồng đồng bộ ở cuối vùng này, trước khi bộ nhớ lô được dùng lại.
- Giao tiếp chính nằm ở bước gộp: sau khi đọc hết file, các bảng riêng được cộng lần lượt vào bảng kết quả bằng một vòng lặp tuần tự gọi `merge()`.

## 3. Agglomeration – Gộp tác vụ

- Một dòng là tác vụ quá nhỏ, nên nhiều dòng được gom thành lô và chia cho các luồng theo nhóm dòng.
- Mỗi luồng cộng dồn vào một bảng riêng. Nhờ đó chỉ cần gộp một lần ở cuối, thay vì đồng bộ sau từng dòng.

## 4. Mapping – Ánh xạ

- **static** (`schedule(static)`): chia mỗi lô thành các đoạn liên tiếp gần bằng nhau, mỗi luồng một đoạn. Chi phí điều phối thấp.
- **dynamic** (`schedule(dynamic,64)`): luồng nào rảnh thì nhận 64 dòng tiếp theo. Cân bằng tải tốt hơn nhưng tốn chi phí điều phối.
- Các dòng log có chi phí xử lý khá đồng đều, nên lợi ích cân bằng tải của dynamic không bù được chi phí thêm (xem mục 6).

## 5. Race condition

Nếu mọi luồng cùng tăng một bộ đếm chung, hai luồng có thể cùng đọc giá trị cũ rồi ghi đè lên nhau, làm mất lượt đếm. Nếu cùng chèn vào một bảng băm, cấu trúc bảng còn có thể bị hỏng.

Cách xử lý là mỗi luồng ghi vào bảng riêng `local[omp_get_thread_num()]`, chỉ gộp sau khi các luồng đã xong. Vùng song song dùng `default(none)` nên mọi biến chia sẻ đều phải khai báo rõ. Cách này không cần khóa trong vòng lặp chính, đổi lại tốn thêm bộ nhớ và thời gian gộp.

Phép gộp là cộng số đếm và hợp tập hợp nên kết quả không phụ thuộc vào thứ tự gộp. Bản song song vì vậy phải cho kết quả giống bản tuần tự; `scripts/build.py` kiểm tra điều này trên dữ liệu mẫu. Trên file đầy đủ, `scripts/verify_full.py` cho PASS cả 5 bảng với static và dynamic 4 luồng (11.175.629 dòng hợp lệ, 575.061 block, 465 cửa sổ thời gian).

## 6. Kết quả trên file đầy đủ (11.175.629 dòng, 4 luồng)

Thời gian trung vị của 5 lần đo, đơn vị ms:

| Bản | Tổng | Min–max | Đọc file | Tính toán | Gộp | Speedup | Hiệu suất |
|---|---|---|---|---|---|---|---|
| Tuần tự | 9369,9 | 9311,0–9694,7 | 3319,7 | 6049,8 | 0 | 1,00 | – |
| static | 5970,7 | 5848,1–6036,0 | 2975,2 | 2019,1 | 654,4 | 1,57 | 39,2% |
| dynamic | 6132,0 | 6088,6–6173,2 | 2956,8 | 2064,4 | 723,5 | 1,53 | 38,2% |

**Vì sao 4 luồng chỉ nhanh hơn 1,57 lần?**

1. Đọc file chạy tuần tự, chiếm 35,4% thời gian bản tuần tự. Theo định luật Amdahl, nếu phần tính toán nhanh đúng 4 lần thì tổng thời gian vẫn là 3319,7 + 6049,8 / 4 ≈ 4832 ms, tức speedup tối đa khoảng 1,94.
2. Riêng phần tính toán nhanh hơn 3,00 lần (static) và 2,93 lần (dynamic), chưa đạt 4 lần.
3. Bước gộp thêm 654 ms (11,0% tổng thời gian) với static và 723 ms (11,8%) với dynamic. Bản tuần tự không có chi phí này.

**static hay dynamic?** static nhanh hơn khoảng 2,6%. Khoảng min–max của hai bản không chồng lên nhau, nên chênh lệch này nhất quán trong 5 lần đo.

## 7. Ảnh hưởng của số luồng (1.000.000 dòng)

| Luồng | Speedup static | Speedup dynamic | Speedup tính toán (static) | Gộp static (ms) | Gộp dynamic (ms) |
|---|---|---|---|---|---|
| 1 | 0,95 | 0,95 | 0,97 | 20,6 | 19,4 |
| 2 | 1,28 | 1,24 | 1,76 | 21,9 | 27,6 |
| 4 | 1,56 | 1,47 | 2,91 | 22,8 | 36,1 |
| 8 | 1,68 | 1,53 | 4,03 | 25,0 | 46,1 |
| 12 | 1,79 | 1,58 | 4,82 | 26,9 | 50,8 |
| 16 | 1,77 | 1,59 | 5,06 | 27,0 | 55,8 |

- Phần tính toán tiếp tục nhanh lên đến 16 luồng, nhưng tổng thời gian gần như không giảm sau 12 luồng vì thời gian đọc file giữ quanh 285–312 ms.
- Với 1 luồng, bản song song chậm hơn tuần tự khoảng 5% do chi phí của OpenMP và bước gộp.
- Thời gian gộp của dynamic tăng nhanh hơn static. Một nguyên nhân có thể là dynamic chia nhỏ từng 64 dòng, khiến cùng một BlockID nằm rải rác trong bảng của nhiều luồng hơn, nên số mục phải gộp nhiều hơn.

## 8. Kết luận

Bản static phù hợp hơn cho bài toán này. Giới hạn chính là đọc file tuần tự, sau đó là bước gộp. Muốn nhanh hơn đáng kể cần cải thiện hai phần này, tăng thêm luồng không giúp nhiều.
