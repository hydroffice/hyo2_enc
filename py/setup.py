import codecs
import os
import re

# Always prefer setuptools over distutils
from setuptools import setup, find_packages, Extension
from Cython.Build import cythonize

# ------------------------------------------------------------------
#                         HELPER FUNCTIONS

here = os.path.abspath(os.path.dirname(__file__))
include_dir = os.path.abspath(os.path.join(here, os.pardir, "cxx", "include"))
if not os.path.exists(include_dir):
    raise RuntimeError('unable to find include folder: %s' % include_dir)
src_dir = os.path.abspath(os.path.join(here, os.pardir, "cxx", "src"))
if not os.path.exists(src_dir):
    raise RuntimeError('unable to find source folder: %s' % src_dir)
conda_include_dir = os.path.abspath(os.path.join(os.environ['CONDA_PREFIX'], "Library", "include"))
if not os.path.exists(conda_include_dir):
    raise RuntimeError('unable to find Conda include folder: %s' % conda_include_dir)
boost_dir = os.path.join(conda_include_dir, "boost")
if not os.path.exists(boost_dir):
    raise RuntimeError('unable to find Boost folder: %s' % conda_include_dir)


def read(*parts):
    # intentionally *not* adding an encoding option to open, See:
    #   https://github.com/pypa/virtualenv/issues/201#issuecomment-3145690
    with codecs.open(os.path.join(here, *parts), 'r') as fp:
        return fp.read()


def find_version(*file_paths):
    version_file = read(*file_paths)
    version_match = re.search(r"^__version__ = ['\"]([^'\"]*)['\"]", version_file, re.M, )
    if version_match:
        return version_match.group(1)

    raise RuntimeError("Unable to find version string.")


def iso8211_src_files():
    src_list = list()
    iso8211_folder = os.path.join(src_dir, 'iso8211')
    for item in os.listdir(iso8211_folder):
        if os.path.splitext(item)[-1] == '.cpp':
            src_list.append(os.path.join(iso8211_folder, item))
    iso8211_data_folder = os.path.join(src_dir, 'iso8211', 'data')
    for item in os.listdir(iso8211_data_folder):
        if os.path.splitext(item)[-1] == '.cpp':
            src_list.append(os.path.join(iso8211_data_folder, item))
    iso8211_interface_folder = os.path.join(src_dir, 'iso8211', 'interface')
    for item in os.listdir(iso8211_interface_folder):
        if os.path.splitext(item)[-1] == '.cpp':
            src_list.append(os.path.join(iso8211_interface_folder, item))
    return src_list


def s57_src_files():
    src_list = iso8211_src_files()
    iso8211_folder = os.path.join(src_dir, 's57')
    for item in os.listdir(iso8211_folder):
        if os.path.splitext(item)[-1] == '.cpp':
            src_list.append(os.path.join(iso8211_folder, item))
    iso8211_data_folder = os.path.join(src_dir, 's57', 'data')
    for item in os.listdir(iso8211_data_folder):
        if os.path.splitext(item)[-1] == '.cpp':
            src_list.append(os.path.join(iso8211_data_folder, item))
    iso8211_interface_folder = os.path.join(src_dir, 's57', 'interface')
    for item in os.listdir(iso8211_interface_folder):
        if os.path.splitext(item)[-1] == '.cpp':
            src_list.append(os.path.join(iso8211_interface_folder, item))
    return src_list


# ------------------------------------------------------------------
#                          POPULATE SETUP

setup(
    name="hyo2.enc",
    version=find_version("hyo2", "enc", "__init__.py"),
    license="LGPLv3 license",

    namespace_packages=[
      "hyo2"
    ],
    packages=find_packages(exclude=[
        "*.tests", "*.tests.*", "tests.*", "tests", "*.test*",
    ]),
    package_data={
        "": ["media/*.png", "media/*.ico", "media/*.icns", "media/*.txt",],
    },
    zip_safe=False,
    setup_requires=[
        "setuptools",
        "wheel",
        "Cython"
    ],
    install_requires=[
        "hyo2.abc2",
        "PySide6"
    ],
    ext_modules=cythonize([
        Extension("hyo2.enc.lib.iso8211.iso8211",
                  sources=["hyo2/enc/lib/iso8211/iso8211.pyx"] + iso8211_src_files(),
                  include_dirs=[include_dir, conda_include_dir],
                  language='c++',
                  ),
        Extension("hyo2.enc.lib.s57.s57",
                  sources=["hyo2/enc/lib/s57/s57.pyx"] + s57_src_files(),
                  include_dirs=[include_dir, conda_include_dir],
                  language='c++',
                  ),
    ], annotate=True),
    python_requires='>=3.8',
    entry_points={
        "gui_scripts": [
        ],
        "console_scripts": [
        ],
    },
    test_suite="tests",

    description="A library and an application to manage S57 files.",
    long_description=(read('README.rst') + '\n\n\"\"\"\"\"\"\"\n\n' +
                      read('HISTORY.rst') + '\n\n\"\"\"\"\"\"\"\n\n' +
                      read('AUTHORS.rst') + '\n\n\"\"\"\"\"\"\"\n\n' +
                      read(os.path.join('docs', 'how_to_contribute.rst'))),
    url="https://github.com/hydroffice/hyo2_enc",
    classifiers=[  # https://pypi.python.org/pypi?%3Aaction=list_classifiers
        'Development Status :: 5 - Production/Stable',
        'Intended Audience :: Science/Research',
        'Natural Language :: English',
        'License :: OSI Approved :: GNU Lesser General Public License v3 (LGPLv3)',
        'Operating System :: OS Independent',
        'Programming Language :: Python',
        'Programming Language :: Python :: 3',
        'Programming Language :: Python :: 3.8',
        'Programming Language :: Python :: 3.9',
        'Programming Language :: Python :: 3.10',
        'Programming Language :: Python :: 3.11',
        'Topic :: Scientific/Engineering :: GIS',
        'Topic :: Office/Business :: Office Suites',
    ],
    keywords="hydrography ocean mapping survey enc chart iso8211",
    author="Giuseppe Masetti",
    author_email="gmasetti@ccom.unh.edu",
)
