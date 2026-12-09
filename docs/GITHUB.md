# GitHub workflow
B tạo repo rỗng, mời A qua Settings > Collaborators. Không chọn Add README nếu push khung có sẵn.
Mỗi issue một branch. B: feat/stats, feat/dot-seq, feat/log-par. A: feat/parser, feat/log-seq, feat/dot-par. Thống nhất header trước.
```bash
git switch main
git pull --ff-only origin main
git switch -c feat/parser
# sửa src/parser.cpp và tests/test_parser.cpp
git add src/parser.cpp tests/test_parser.cpp
git diff --cached
git commit -m "feat: implement parser and tests"
git push -u origin feat/parser
```
Mở PR vào main, người còn lại review, chạy test, merge. Sau merge, cập nhật main rồi tạo branch mới. Nếu conflict: git fetch origin; git merge origin/main; sửa marker conflict, git add file, git commit, git push. Không force push main. Không commit token hoặc dữ liệu lớn.
Ngày 1-2: hợp đồng, parser, dot-seq. Ngày 3-5: stats, seq/par, CLI, test. Ngày 6-7: benchmark. Ngày 8-9: báo cáo, slide. Ngày 10: nghiệm thu.
