#!/usr/bin/env python3
"""csImgTracker on csorchestrator 1.0: the application built for every platform against the releases of the libraries,
and its deployment, ready to run.

    csorchestrator --recipe csImgTracker_project.py describe
    csorchestrator --recipe csImgTracker_project.py run
    csorchestrator --recipe csImgTracker_project.py generate github
"""

import tomllib
from pathlib import Path

from csorchestrator.api.project import Project, standard_profiles
from csorchestrator.api.recipe import Recipe
from csorchestrator.backends.github_workflow import FromGit, Triggers
from csorchestrator.domain.quality import Check
from csorchestrator.toolbox import cscmake, smoke
from csorchestrator.toolbox.cscmake import DEBUG, PARANOID, REL_WITH_DEB_INFO, RELEASE, CsCMake

VERSION = tomllib.loads((Path(__file__).parent / "pyproject.toml").read_text(encoding="utf-8"))["project"]["version"]
"""The version of the release, the final one: the project's (``pyproject.toml``; the same in ``CMakeLists.txt``)."""
CSCMAKE_REF = "v1.4.0-rc3"
"""The first csCMake with csCMake in ``<workspace>/src/csCMake`` (its layout ``standalone`` too)."""
CONFIGURATIONS = (DEBUG, RELEASE, REL_WITH_DEB_INFO, PARANOID)


def create_recipe() -> Recipe:
    p = Project(
        "csImgTracker", variants=cscmake.default_variants(), git="https://github.com/cscosine", depth=1, version=VERSION
    )
    p.repo("csCMake", ref=CSCMAKE_REF)
    tpl = p.provider("third_party_base_libs", version="0.2.0-rc1")
    foundation = p.provider("csfoundation", version="0.5.0-rc2")
    qt = p.provider("csqt6", version="6.12.0-cs.1")
    cv = p.provider("csopencvcpu", version="5.1.0-cpu.7-rc1")

    # no tests: no coverage nor sanitize
    app = p.self_repo().build(CsCMake(*CONFIGURATIONS, checks=(Check.TIDY,)))
    app.depends_on(tpl["eigen3"], foundation["csCore", "csVisOpenGL"], qt["qt6"], cv["opencv"])
    app.publish()
    app.deployment("app").smoke("bin/csImgTracker", "--smoke", requires=smoke.qt_gui(), assessor=smoke.opengl(4, 1))
    return p.recipe(
        profiles=standard_profiles(),
        # Monday 05:40 CET: after csoptimization, before csSkiTracker
        triggers=Triggers(branches=("main",), schedule="40 4 * * 1"),
        csorchestrator=FromGit("next"),
    )
