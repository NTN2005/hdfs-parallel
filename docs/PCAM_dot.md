# PCAM – A1 (tích vô hướng)

Mã nguồn: `src/dot_seq.cpp`, `src/dot_par.cpp`. Số liệu: `results/report_windows/dot/` (đo ngày 28/12/2026).

## 1. Partitioning – Phân rã

Phân rã theo dữ liệu. Tác vụ nhỏ nhất là một phép nhân `a[i] * b[i]`. Các tác vụ độc lập với nhau.

## 2. Communication – Giao tiếp

Các luồng chỉ đọc chung hai vectơ. Giao tiếp duy nhất là cộng các tổng riêng thành tổng chung ở cuối.

## 3. Agglomeration – Gộp tác vụ

`schedule(static)` gom các chỉ số liên tiếp thành p đoạn, mỗi đoạn khoảng N / p phần tử. Mỗi luồng đọc một vùng nhớ liên tục và chỉ có một tổng riêng phải gộp.

## 4. Mapping – Ánh xạ

Mỗi luồng nhận một đoạn. Khối lượng tính của mọi phần tử như nhau nên chia sẵn từ đầu, không cần dynamic.

## 5. Hai phương án gộp tổng

- **reduction** (`dot_par`): `reduction(+:sum)` cho mỗi luồng một bản sao của `sum`, OpenMP tự cộng lại ở cuối.
- **local** (`dot_local`): mỗi luồng cộng vào `subtotal`, xong vòng lặp thì ghi một lần vào `partial[t]`. Sau vùng song song, một luồng cộng các ô lại.

Cả hai đều không có race condition vì trong vòng lặp mỗi luồng chỉ ghi vào biến của riêng mình. Không dùng khóa nên không có deadlock.

## 6. Sai số

Phép cộng số thực dấu phẩy động không có tính kết hợp. Thứ tự cộng khác nhau có thể làm lệch vài chữ số cuối, nên kết quả được so bằng sai số, không so bằng `==`. Cả 195 lần đo đều đạt ngưỡng của script đo.

## 7. Kết quả với N = 10^8

Thời gian tính toán, trung vị của 5 lần đo, đơn vị ms. Bản tuần tự: 95,5 ms.

| Luồng | reduction | Speedup | local | Speedup |
|---|---|---|---|---|
| 1 | 80,6 | 1,19 | 102,1 | 0,94 |
| 2 | 70,7 | 1,35 | 78,8 | 1,21 |
| 4 | 65,6 | 1,46 | 76,0 | 1,26 |
| 8 | 51,8 | 1,84 | 50,4 | 1,90 |
| 12 | 43,4 | 2,20 | 42,1 | 2,27 |
| 16 | 35,8 | 2,66 | 36,1 | 2,64 |

- Từ 8 luồng trở lên, hai phương án nhanh gần như nhau. Ở 1 đến 4 luồng, số đo dao động mạnh nên chưa kết luận được.
- Speedup thấp hơn nhiều so với số luồng vì bài toán bị giới hạn bởi băng thông bộ nhớ.
- Với N = 10^6, bản song song chậm hơn bản tuần tự: chi phí tạo và đồng bộ luồng lớn hơn phần thời gian tiết kiệm được.
