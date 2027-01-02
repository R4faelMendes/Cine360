use aurora_asset::{AssetKind, AssetFile, AssetSlot, Compression, RgbaImage, encode, decode};
use std::{fs,path::Path};
fn main() {
    let title = "434E5001";
    let out=Path::new("build/Aurora");
    fs::create_dir_all(out).unwrap();
    for kind in [AssetKind::Cover,AssetKind::IconBanner] {
        let mut app=AssetFile::new();
        let dims=match kind {
            AssetKind::Cover=>vec![(AssetSlot::Cover,"Capa",900,600)],
            _=>vec![(AssetSlot::Icon,"Icone",64,64),(AssetSlot::Banner,"Banner",420,95)],
        };
        let compression=if kind==AssetKind::Cover {Compression::Dxt} else {Compression::None};
        for &(slot,name,w,h) in &dims {
            let pix=fs::read(format!("build/{name}.rgba")).unwrap();
            assert_eq!(pix.len(),(w*h*4) as usize);
            let image=RgbaImage::from_raw(w,h,pix).unwrap();
            app.set(slot,Some(encode(&image,compression).unwrap()));
        }
        let filename=format!("{}{title}.asset",kind.file_prefix());
        let dest=out.join(&filename);
        fs::write(&dest,app.to_bytes()).unwrap();
        let data=fs::read(&dest).unwrap();
        let file=AssetFile::parse(&data).unwrap();
        assert_eq!(file.primary_kind(),Some(kind));
        for (slot,name,w,h) in dims {
            let decoded=decode(file.get(slot).unwrap()).unwrap();
            assert_eq!(decoded.dimensions(),(w,h));
            let orig=fs::read(format!("build/{name}.rgba")).unwrap();
            let raw=decoded.into_raw();
            let delta=orig.iter().zip(&raw).map(|(a,b)|a.abs_diff(*b) as u64).sum::<u64>() as f64 / orig.len() as f64;
            assert!(delta<4.0 && (kind==AssetKind::Cover || delta==0.0));
            println!("{} {} bytes, {} {}x{} roundtrip mean error {:.3}/255",filename,data.len(),name,w,h,delta);
            fs::write(format!("build/{name}-checked.rgba"),raw).unwrap();
        }
    }
}
