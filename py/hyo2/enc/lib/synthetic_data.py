import logging
import random

import numpy as np

logger = logging.getLogger(__name__)


class SyntheticData:

    @classmethod
    def create_blue_notes(
        cls, nr_of_blue_notes=1000,
        random_seed=8880,
        as_list_of_lists=False,
    ) -> list[list[float]]:

        rng = random.Random(random_seed)

        lol = [[], [], []]
        for i in range(nr_of_blue_notes):
            lol[0].append(33.0 + rng.uniform(1, 10))
            lol[1].append(-23.4543 + rng.uniform(1, 10))
            lol[2].append('test_%s' % i)

        if as_list_of_lists:
            return lol

        lon = []
        for i in range(len(lol[0])):
            lon.append([lol[0][i], lol[1][i], lol[2][i]])

        return lon

    @classmethod
    def create_soundings(
        cls, nr_of_soundings=1000,
        random_seed=8880,
        as_list_of_lists=False,
    ) -> list[list[float]]:

        rng = random.Random(random_seed)

        lonlat = np.zeros((nr_of_soundings, 3), np.float64)
        for i in range(lonlat.shape[0]):
            lonlat[i][0] = 33.0 + rng.uniform(1, 10)
            lonlat[i][1] = -23.4543 + rng.uniform(1, 10)
            lonlat[i][2] = 12.3 + rng.uniform(0, 10)
        lop: list[list[float]] = lonlat.tolist()

        if not as_list_of_lists:
            return lop

        lol = [[], [], []]
        for x, y, z in lop:
            lol[0].append(x)
            lol[1].append(y)
            lol[2].append(z)

        return lol

    @classmethod
    def create_tin_edges(
        cls,
        nr_of_edges: int = 3,
        random_seed: int = 8880,
        as_list_of_list: bool = True,
    ) -> tuple[list[list[float]], list[list[float]]]:
        """Return the paired endpoints of a closed ring in generation order.

        With as_list_of_list=True, each collection contains a longitude list
        and a latitude list. Otherwise, each collection contains
        [longitude, latitude] rows.
        """
        if nr_of_edges < 3:
            raise ValueError("A closed ring requires at least three edges")

        rng = random.Random(random_seed)
        starts = [
            (33.0 + rng.uniform(1, 10), 24.0 + rng.uniform(1, 10))
            for _ in range(nr_of_edges)
        ]
        ends = starts[1:] + starts[:1]

        if as_list_of_list:
            return [list(column) for column in zip(*starts)], [
                list(column) for column in zip(*ends)
            ]
        return [list(point) for point in starts], [list(point) for point in ends]
