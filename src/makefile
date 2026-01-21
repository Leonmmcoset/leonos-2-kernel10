TOOLPATH = ../z_tools/
INCPATH  = ../z_tools/haribote/

MAKE     = $(TOOLPATH)make.exe -r
EDIMG    = $(TOOLPATH)edimg.exe
IMGTOL   = $(TOOLPATH)imgtol.com
VERSION  = ..\leonversion.exe
COPY     = copy
DEL      = del

# �f�t�H���g����

default :
	$(MAKE) leonos2.img

# Pattern rule to build .lef files from subdirectories
%/%.lef :
	$(MAKE) -C $(dir $@)

# �t�@�C�������K��

leonos2.img : haribote/ipl09.bin haribote/haribote.sys Makefile \
		a/a.lef hello3/hello3.lef hello4/hello4.lef hello5/hello5.lef \
		winhelo/winhelo.lef winhelo2/winhelo2.lef winhelo3/winhelo3.lef \
		star1/star1.lef stars/stars.lef stars2/stars2.lef \
		lines/lines.lef walk/walk.lef tcount/tcount.lef \
		beepdown/beepdown.lef color/color.lef color2/color2.lef \
		sosu/sosu.lef sosu2/sosu2.lef sosu3/sosu3.lef \
		type/type.lef iroha/iroha.lef chklang/chklang.lef \
		notrec/notrec.lef bball/bball.lef invader/invader.lef \
		calc/calc.lef tview/tview.lef mmlplay/mmlplay.lef gview/gview.lef \
		version/version.lef files/files.lef
	$(EDIMG)   imgin:../z_tools/fdimg0at.tek \
		wbinimg src:haribote/ipl09.bin len:512 from:0 to:0 \
		copy from:haribote/haribote.sys to:@: \
		copy from:ipl09.nas to:@: \
		copy from:readme.txt to:@: \
		copy from:readmecn.txt to:@: \
		copy from:cn.txt to:@: \
		copy from:nihongo/chinese.fnt to:@: \
		copy from:make.bat to:@: \
		copy from:a/a.lef to:@: \
		copy from:hello3/hello3.lef to:@: \
		copy from:hello4/hello4.lef to:@: \
		copy from:hello5/hello5.lef to:@: \
		copy from:winhelo/winhelo.lef to:@: \
		copy from:winhelo2/winhelo2.lef to:@: \
		copy from:winhelo3/winhelo3.lef to:@: \
		copy from:star1/star1.lef to:@: \
		copy from:stars/stars.lef to:@: \
		copy from:stars2/stars2.lef to:@: \
		copy from:lines/lines.lef to:@: \
		copy from:walk/walk.lef to:@: \
		copy from:tcount/tcount.lef to:@: \
		copy from:beepdown/beepdown.lef to:@: \
		copy from:color/color.lef to:@: \
		copy from:color2/color2.lef to:@: \
		copy from:sosu/sosu.lef to:@: \
		copy from:sosu2/sosu2.lef to:@: \
		copy from:sosu3/sosu3.lef to:@: \
		copy from:type/type.lef to:@: \
		copy from:iroha/iroha.lef to:@: \
		copy from:chklang/chklang.lef to:@: \
		copy from:euc.txt to:@: \
		copy from:notrec/notrec.lef to:@: \
		copy from:bball/bball.lef to:@: \
		copy from:invader/invader.lef to:@: \
		copy from:calc/calc.lef to:@: \
		copy from:tview/tview.lef to:@: \
		copy from:mmlplay/mmlplay.lef to:@: \
		copy from:mmldata/kirakira.mml to:@: \
		copy from:mmldata/fujisan.mml to:@: \
		copy from:mmldata/daigo.mml to:@: \
		copy from:mmldata/daiku.mml to:@: \
		copy from:gview/gview.lef to:@: \
		copy from:pictdata/fujisan.jpg to:@: \
		copy from:pictdata/night.bmp to:@: \
		copy from:pictdata/china.jpg to:@: \
		copy from:nihongo/nihongo.fnt to:@: \
		copy from:version/version.lef to:@: \
		copy from:files/files.lef to:@: \
		imgout:leonos2.img

# �R�}���h

run :
	$(MAKE) leonos2.img
	$(COPY) leonos2.img ..\z_tools\qemu\fdimage0.bin
	$(MAKE) -C ../z_tools/qemu

install :
	$(MAKE) leonos2.img
	$(IMGTOL) w a: leonos2.img

full :
	$(MAKE) -C haribote
	$(MAKE) -C apilib
	$(MAKE) -C a
	$(MAKE) -C hello3
	$(MAKE) -C hello4
	$(MAKE) -C hello5
	$(MAKE) -C winhelo
	$(MAKE) -C winhelo2
	$(MAKE) -C winhelo3
	$(MAKE) -C star1
	$(MAKE) -C stars
	$(MAKE) -C stars2
	$(MAKE) -C lines
	$(MAKE) -C walk
	$(MAKE) -C tcount
	$(MAKE) -C beepdown
	$(MAKE) -C color
	$(MAKE) -C color2
	$(MAKE) -C sosu
	$(MAKE) -C sosu2
	$(MAKE) -C sosu3
	$(MAKE) -C type
	$(MAKE) -C iroha
	$(MAKE) -C chklang
	$(MAKE) -C notrec
	$(MAKE) -C bball
	$(MAKE) -C invader
	$(MAKE) -C calc
	$(MAKE) -C tview
	$(MAKE) -C mmlplay
	$(MAKE) -C gview
	$(MAKE) -C version
	$(MAKE) -C files
	$(MAKE) leonos2.img

run_full :
	$(MAKE) full
	$(COPY) leonos2.img ..\z_tools\qemu\fdimage0.bin
	$(MAKE) -C ../z_tools/qemu

install_full :
	$(MAKE) full
	$(IMGTOL) w a: leonos2.img

run_os :
	$(MAKE) -C haribote
	$(MAKE) run

clean :
# �������Ȃ�

src_only :
	$(MAKE) clean
	-$(DEL) leonos2.img

clean_full :
	$(MAKE) -C haribote		clean
	$(MAKE) -C apilib		clean
	$(MAKE) -C a			clean
	$(MAKE) -C hello3		clean
	$(MAKE) -C hello4		clean
	$(MAKE) -C hello5		clean
	$(MAKE) -C winhelo		clean
	$(MAKE) -C winhelo2		clean
	$(MAKE) -C winhelo3		clean
	$(MAKE) -C star1		clean
	$(MAKE) -C stars		clean
	$(MAKE) -C stars2		clean
	$(MAKE) -C lines		clean
	$(MAKE) -C walk			clean
	$(MAKE) -C tcount		clean
	$(MAKE) -C beepdown		clean
	$(MAKE) -C color		clean
	$(MAKE) -C color2		clean
	$(MAKE) -C sosu			clean
	$(MAKE) -C sosu2		clean
	$(MAKE) -C sosu3		clean
	$(MAKE) -C type			clean
	$(MAKE) -C files		clean
	$(MAKE) -C iroha		clean
	$(MAKE) -C chklang		clean
	$(MAKE) -C notrec		clean
	$(MAKE) -C bball		clean
	$(MAKE) -C invader		clean
	$(MAKE) -C calc			clean
	$(MAKE) -C tview		clean
	$(MAKE) -C mmlplay		clean
	$(MAKE) -C gview		clean
	$(MAKE) -C version		clean

src_only_full :
	$(MAKE) -C haribote		src_only
	$(MAKE) -C apilib		src_only
	$(MAKE) -C a			src_only
	$(MAKE) -C hello3		src_only
	$(MAKE) -C hello4		src_only
	$(MAKE) -C hello5		src_only
	$(MAKE) -C winhelo		src_only
	$(MAKE) -C winhelo2		src_only
	$(MAKE) -C winhelo3		src_only
	$(MAKE) -C star1		src_only
	$(MAKE) -C stars		src_only
	$(MAKE) -C stars2		src_only
	$(MAKE) -C lines		src_only
	$(MAKE) -C walk			src_only
	$(MAKE) -C tcount		src_only
	$(MAKE) -C beepdown		src_only
	$(MAKE) -C color		src_only
	$(MAKE) -C color2		src_only
	$(MAKE) -C sosu			src_only
	$(MAKE) -C sosu2		src_only
	$(MAKE) -C sosu3		src_only
	$(MAKE) -C type			src_only
	$(MAKE) -C iroha		src_only
	$(MAKE) -C chklang		src_only
	$(MAKE) -C notrec		src_only
	$(MAKE) -C bball		src_only
	$(MAKE) -C invader		src_only
	$(MAKE) -C calc			src_only
	$(MAKE) -C tview		src_only
	$(MAKE) -C mmlplay		src_only
	$(MAKE) -C gview		src_only
	$(MAKE) -C version		src_only
	$(MAKE) -C files		src_only
	-$(DEL) leonos2.img

refresh :
	$(MAKE) full
	$(MAKE) clean_full
	-$(DEL) leonos2.img

version :
	$(VERSION)
