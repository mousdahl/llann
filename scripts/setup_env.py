"""Create and populate the local Python virtual environment with CMake, Ninja, and Clang."""

from __future__ import annotations

import os
import pathlib
import subprocess
import sys
import venv

REPO_ROOT = pathlib.Path(__file__).resolve().parent.parent
VENV_DIR = REPO_ROOT / ".venv"
REQUIREMENTS = REPO_ROOT / "requirements.txt"


def venv_bin(name: str) -> pathlib.Path:
    if os.name == "nt":
        return VENV_DIR / "Scripts" / f"{name}.exe"
    return VENV_DIR / "bin" / name


def build_cert_env(python_exe: pathlib.Path) -> dict[str, str]:
    env = os.environ.copy()
    extra_ca = env.get("NODE_EXTRA_CA_CERTS")
    if extra_ca and not env.get("SSL_CERT_FILE"):
        extra_path = pathlib.Path(extra_ca)
        if extra_path.is_file():
            certifi_path = subprocess.check_output(
                [str(python_exe), "-c", "import certifi; print(certifi.where())"],
                text=True,
            ).strip()
            combined = VENV_DIR / "cacert.pem"
            combined.write_text(
                pathlib.Path(certifi_path).read_text(encoding="utf-8")
                + "\n"
                + extra_path.read_text(encoding="utf-8"),
                encoding="utf-8",
            )
            env["SSL_CERT_FILE"] = str(combined)
    return env


def main() -> int:
    if not VENV_DIR.exists():
        print(f"Creating virtual environment at {VENV_DIR} ...")
        venv.EnvBuilder(with_pip=True).create(VENV_DIR)

    python_exe = venv_bin("python")
    subprocess.run(
        [str(python_exe), "-m", "pip", "install", "--upgrade", "pip"],
        check=True,
    )
    subprocess.run(
        [str(python_exe), "-m", "pip", "install", "-r", str(REQUIREMENTS)],
        check=True,
    )

    env = build_cert_env(python_exe)
    subprocess.run(
        [str(venv_bin("clang-tool-chain")), "install", "clang"],
        check=True,
        env=env,
    )

    activate = (
        r".\.venv\Scripts\Activate.ps1" if os.name == "nt" else "source .venv/bin/activate"
    )
    print("\nEnvironment ready!")
    print(f"  Activate: {activate}")
    print("  Configure: cmake --preset debug")
    print("  Build:     cmake --build --preset debug")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
