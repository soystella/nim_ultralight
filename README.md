# nim_ultralight

Minimalist Nim wrapper and runner for the [Ultralight](https://ultralig.ht) HTML rendering engine.

## Usage

Navigate to the `build` directory and run the binary with an optional flag and a target URL or local file:

```bash
cd build
./stellar_nim_ul [flag] <target>
```

### Flags

| Flag | Description |
| :--- | :--- |
| `-x` | Forces fullscreen mode *(experimental / buggy)* |

### Target Parameters (`<target>`)

| Format | Description | Example |
| :--- | :--- | :--- |
| `https://*` | Loads any remote HTTPS URL | `./stellar_nim_ul https://example.com` |
| `https://localhost*` | Loads a local dev server *(recommended for local apps)* | `./stellar_nim_ul https://localhost:8080` |
| `/*.html` | Loads a local HTML file directly from disk | `./stellar_nim_ul /home/user/index.html` |

## Bug Reports

This project is an early wrapper—if you run into crashes, rendering glitches, or fullscreen issues, feel free to [open an issue](https://github.com).
