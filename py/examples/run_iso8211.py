import pyximport

pyximport.install()

from hyo2.enc.lib.iso8211.iso8211 import Iso8211


def test_iso():
    test_enc = "C:/code/hyo/qc/qc/data/input/H12488_add_CS_input.000"
    iso = Iso8211()

    # set the file to open
    iso.set_input_filename(test_enc)
    file_from_iso = iso.input_filename()
    print("file: %s" % file_from_iso)

    # read and parse the content
    iso.read()
    print("size: %s" % iso.blob_size())
    print("parsed")

    # inspect the read DDF
    ddf = iso.input_ddf
    print("%s" % ddf)
    print("is valid: %s\n" % ddf.is_valid)

    # inspect the read DDR
    ddr = ddf.ddr
    print("%s" % ddr)
    print("is valid: %s" % ddr.is_valid)

    # inspect the read DDR Leader
    ddr_ldr = ddr.leader
    print("%s" % ddr_ldr)
    print("is valid: %s\n" % ddr_ldr.is_valid)

    # inspect the read DDR Directory
    ddr_dir = ddr.directory
    print("%s" % ddr_dir)
    print("is valid: %s\n" % ddr_dir.is_valid)

    # inspect the read DDR DDA
    ddr_dda = ddr.dda
    print("%s" % ddr_dda)
    print("is valid: %s\n" % ddr_dda.is_valid)

    # inspect the read DRS
    drs = ddf.drs
    for dr in drs[1922:1924]:
        print("%s" % dr)
        print("is valid: %s" % dr.is_valid)

        # inspect the read DDR Leader
        dr_ldr = dr.leader
        print("%s" % dr_ldr)
        print("is valid: %s" % dr_ldr.is_valid)

        # inspect the read DDR Directory
        dr_dir = dr.directory
        print("%s" % dr_dir)
        print("is valid: %s" % dr_dir.is_valid)

        # inspect the read DDR UDA
        dr_uda = dr.uda
        print("%s" % dr_uda)
        print("is valid: %s" % dr_uda.is_valid)


test_iso()
