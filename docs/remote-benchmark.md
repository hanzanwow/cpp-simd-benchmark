# รัน benchmark บนเครื่องกลางผ่าน SSH

ตัวเลขทุกตัวในรายงานต้องวัดจาก **เครื่องกลางเครื่องเดียว** (AMD Ryzen 9 5900HX, Ubuntu 26.04, GCC 15.2) ซึ่งเป็นเครื่องที่แจ้งไว้ในฟอร์มกลุ่ม
คู่มือนี้สำหรับสมาชิกที่เครื่องตัวเองรันโค้ด AVX2 ไม่ได้ เช่น Mac ชิป Apple Silicon

วิธีทำงาน:

1. เขียนโค้ด commit และ push บนเครื่องตัวเองด้วยบัญชี GitHub ของตัวเอง
2. SSH เข้าเครื่องกลาง แล้ว `git pull`
3. รัน benchmark ผ่าน `scripts/with-bench-lock.sh` ทุกครั้ง

> อย่านำเวลาที่วัดบน GitHub Actions ไปใส่รายงาน runner ใช้ CPU ร่วมกับงานอื่น ตัวเลขจึงแกว่ง

## ตั้งค่าครั้งแรกบน Mac

**1. ติดตั้ง Tailscale**

- ดาวน์โหลดจาก <https://tailscale.com/download/mac> แล้วล็อกอิน
- ส่งชื่อบัญชีที่แอปแสดงให้เจ้าของเครื่อง เช่น `somchai@github`

**2. ส่ง SSH public key ให้เจ้าของเครื่อง**

- ถ้าเคยเพิ่ม SSH key ไว้ใน GitHub แล้ว บอกแค่ GitHub username ก็พอ
- ถ้ายังไม่มี key ให้สร้างก่อน:

```sh
ssh-keygen -t ed25519
cat ~/.ssh/id_ed25519.pub   # ส่งข้อความที่ได้ให้เจ้าของเครื่อง
```

ส่งเฉพาะไฟล์ `.pub` เท่านั้น ไฟล์ที่ไม่มี `.pub` คือ private key ห้ามส่งให้ใคร

**3. รับคำเชิญ**

- เปิดลิงก์แชร์ Tailscale ที่เจ้าของเครื่องส่งมา แล้วกด Accept
- เครื่องกลางจะโผล่ในแอป Tailscale ของคุณ

**4. เพิ่ม host ใน `~/.ssh/config`**

ใช้ IP และ username ที่เจ้าของเครื่องส่งให้:

```sshconfig
Host simd-bench
    HostName <tailscale-ip-ของเครื่องกลาง>
    Port 2222
    User <linux-username-ของคุณ>
```

ทดสอบด้วย `ssh simd-bench`

## ตั้งค่าครั้งแรกบนเครื่องกลาง

**1. ตั้งชื่อ git ของตัวเอง (สำคัญที่สุด)**

คะแนน Git workflow ดูจาก commit history รายคน
ใช้อีเมลเดียวกับที่ผูกไว้ใน GitHub ไม่อย่างนั้น commit จะไม่ถูกนับเป็นของคุณ

```sh
git config --global user.name  "ชื่อของคุณ"
git config --global user.email "อีเมลที่ผูกกับ GitHub"
```

บัญชีของคุณบนเครื่องกลางตั้ง `user.useConfigOnly` ไว้แล้ว
ถ้ายังไม่ได้ตั้งสองบรรทัดข้างบน git จะไม่ยอม commit
แบบนี้ commit ของคุณจะไม่ไปอยู่ใต้ชื่อคนอื่นโดยไม่ตั้งใจ

**2. clone repo**

repo เป็น public จึง pull ผ่าน HTTPS ได้โดยไม่ต้องล็อกอิน:

```sh
git clone https://github.com/hanzanwow/cpp-simd-benchmark.git
```

**3. ถ้าจะ push จากเครื่องกลาง (เช่น commit ไฟล์ผลลัพธ์)**

ใช้ key ที่อยู่บน Mac ผ่าน agent forwarding ไม่ต้องคัดลอก key มาไว้บนเครื่องกลาง และต้องเป็น collaborator ของ repo ก่อน

```sh
# บน Mac
ssh-add --apple-use-keychain ~/.ssh/id_ed25519
ssh -A simd-bench

# บนเครื่องกลาง ภายใน repo
git remote set-url --push origin git@github.com:hanzanwow/cpp-simd-benchmark.git
```

## รัน benchmark

build และ test ทำนอก lock ได้ แต่ขั้นวัดต้องครอบด้วย `scripts/with-bench-lock.sh` ทุกครั้ง เพื่อไม่ให้มีสองคนวัดพร้อมกัน:

```sh
cd ~/cpp-simd-benchmark && git pull
cmake -B build && cmake --build build   # build (เช็กก่อนว่าไม่มีใครวัดอยู่ ดูหัวข้อมารยาท)
ctest --test-dir build                  # ตรวจความถูกต้องก่อนวัด

scripts/with-bench-lock.sh scripts/run_bench.sh                    # ถ้ามีคนใช้อยู่ จะบอกชื่อแล้วจบทันที
BENCH_LOCK_WAIT=1 scripts/with-bench-lock.sh scripts/run_bench.sh  # หรือรอคิวจนกว่าจะว่าง
```

- lock จะถูกถือไว้ตลอดทั้ง sweep จนกว่า `run_bench.sh` จะจบ
- บนเครื่องตัวเองรัน `scripts/run_bench.sh` ตรงๆ ได้เลย เพราะไม่มีไฟล์ lock (ตัวเลขจากเครื่องตัวเองใช้ในรายงานไม่ได้)
- ใช้ `perf` ได้เฉพาะ event ฝั่ง user-space เช่น `perf stat -e instructions:u,cycles:u -- <โปรแกรม>`
- เช็กว่าตอนนี้ใครใช้เครื่องอยู่: `cat /srv/simd-bench/bench.lock` และ `who`

## มารยาทในการใช้เครื่องร่วมกัน

- **บอกในกลุ่มก่อนรันรอบยาว** เครื่องนี้เป็นโน้ตบุ๊กที่เจ้าของใช้งานอยู่ด้วย
- **ระหว่างที่คนอื่นถือ lock อย่า compile หรือรันอะไรหนัก** งานพวกนี้แย่ง CPU และ memory bandwidth ทำให้ตัวเลขของเขาเพี้ยน ก่อนลงมือให้เช็กด้วย `flock -n /srv/simd-bench/bench.lock true || echo busy`
- **อย่าทิ้ง process ค้างไว้** RAM ทั้งเครื่องมี 16 GB และใช้ร่วมกับเจ้าของ

## แก้ปัญหา

| อาการ | สาเหตุที่เป็นไปได้ |
|---|---|
| `Connection timed out` | Tailscale ฝั่งใดฝั่งหนึ่งปิดอยู่, เครื่องกลางหลับ, หรือ IP ไม่ตรง (ดู IP ในแอป Tailscale ของตัวเอง) |
| `Permission denied (publickey)` | key ไม่ตรงกับที่ส่งให้เจ้าของเครื่อง ลอง `ssh -v simd-bench` แล้วดูว่าใช้ key ไหน |
| git ขึ้น `no email was given and auto-detection is disabled` | ยังไม่ได้ตั้ง `user.name` / `user.email` (ดูหัวข้อตั้งค่าบนเครื่องกลาง ข้อ 1) |
| `perf` ขึ้น `perf_event_paranoid` | ค่าบนเครื่องกลางถูกรีเซ็ต แจ้งเจ้าของเครื่อง |
| `with-bench-lock: bench host busy` | มีคนรันอยู่ รอ หรือใช้ `BENCH_LOCK_WAIT=1` |
| VS Code Remote-SSH ขึ้น `administratively prohibited` | บัญชีบนเครื่องกลางปิด port forwarding ไว้ ให้เขียนโค้ดบน Mac แล้วใช้ SSH แค่ `git pull` กับรันคำสั่ง ถ้าจำเป็นต้องใช้จริง ขอเจ้าของเครื่องเปิดให้ |
