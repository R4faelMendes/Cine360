$env:RUSTFLAGS='--cfg target_os="xbox360" -Aexplicit_builtin_cfgs_in_flags -C relocation-model=static'
cargo build --release --manifest-path work/display/Cargo.toml --target powerpc-unknown-linux-gnu *> work/vid.log
Get-Content work/vid.log -First 22


