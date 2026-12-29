#![no_std]
use xbox360_video::{Display,FrameSize,FrameView};
static mut SCREEN: Option<Display>=None;
#[panic_handler]
fn panic(_: &core::panic::PanicInfo)->!{loop{}}
#[unsafe(no_mangle)]
pub extern "C" fn start_display()->i32{
 match Display::new(){Ok(d)=>{let s=d.size();unsafe{SCREEN=Some(d)};((s.width<<16)|s.height) as i32},Err(e)=>{use xbox360_video::{DisplayError::*,BufferKind};match e {AlreadyOpen=> -1, UnsupportedMode{..}=> -2, UnsupportedWindow{..}=> -3, OutOfMemory{buffer:BufferKind::Ring}=> -4, OutOfMemory{..}=> -5}}}
}
#[unsafe(no_mangle)]
pub unsafe extern "C" fn draw_display(data:*const u32,w:u32,h:u32){
 unsafe{
 if let Some(d)=&mut *(&raw mut SCREEN){
 let pix=core::slice::from_raw_parts(data,(w*h) as usize);
 if let Some(frame)=FrameView::new(pix,FrameSize{width:w,height:h},w){d.present(frame)}
 }
 }
}
#[unsafe(no_mangle)]
pub extern "C" fn close_display(){unsafe{SCREEN=None}}


