Development notes
=================

PyPi
----

Some instructions can be found `here <https://packaging.python.org/tutorials/packaging-projects/>`_:

* ``pip install --upgrade build``
* ``pip install --upgrade twine``
* ``python setup.py clean --all bdist_wheel``
* ``twine upload --repository pypi dist/*``

Remember to set the API token in the `.pypirc` setup file.
