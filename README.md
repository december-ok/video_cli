# cpp_video_cli

터미널(CLI)에서 60fps로 동영상을 재생하는 C++ 프로젝트입니다. FFmpeg 라이브러리를 사용하여 동영상을 디코딩하고, ANSI 이스케이프 코드로 컬러 영상을 출력합니다.

## 빌드 및 실행

```bash
sudo apt-get install libavcodec-dev libavformat-dev libswscale-dev libavutil-dev
make
./cpp_video_cli --file sample.mp4 --fps 60 --width 120 --height 40
```

## 주요 특징
- **FFmpeg 기반 디코딩**: libavcodec, libavformat, libswscale, libavutil 사용
- **터미널 TrueColor(24bit) 지원**: ANSI 이스케이프 코드로 색상 출력
- **상단 반 블록 문자(▀, U+2580) 사용**: 한 문자에 두 픽셀 표현, 세로 해상도 2배 활용
- **더블 버퍼링**: 전체 화면 지우지 않고 커서만 이동해 깜빡임 최소화
- **프레임 타이밍 제어**: std::chrono로 60fps 유지
- **CLI 인자 지원**: --file, --fps, --width, --height

## 최적화 포인트
- 한 프레임의 ANSI 문자열을 큰 버퍼에 모두 채운 뒤, `fwrite`로 한 번에 출력 (시스템 콜 최소화)
- 터미널 해상도에 맞춰 swscale로 리사이즈 (예: 120x40)

## 실제 동작 예시

![asciinema 예시](https://asciinema.org/a/your-cast-id.svg)

## 참고/성능 노트
- 출력 문자열 버퍼링으로 `printf` 호출 최소화
- swscale의 SIMD 가속 활용
- 터미널 출력 속도가 병목이 될 수 있음

---

포트폴리오/깃허브 업로드 시, 실제 동작 GIF나 asciinema 링크를 README 상단에 첨부하세요.
