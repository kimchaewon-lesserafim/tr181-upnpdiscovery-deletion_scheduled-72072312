# How to setup initial repo

[[_TOC_]]

## Setup your repository

1. Clone this repository
1. Create your new gitlab repository (do not initialize with a README)
1. cd into the cloned version of this repository, and execute the following commands:

    ```
    rm -rf .git
    git init
    git remote add origin SSH_URL_OF_YOUR_REPO
    git add .
    git commit -m "Initial commit"
    git push -u origin master
    ```

You should now have a copy of this repository.

## BAF

Setting up your component starts with setting up the `baf.yml` file.

Complete the `baf.yml` file to reflect your project. A detailed baf example can be found [here](https://gitlab.com/soft.at.home/sofa/gitlab-ci/baf/-/blob/main/baf-example.yml).

## Gitlab-CI

The `gitlab-ci.yml` defines some variables to configure your pipelines. The variables prefixed with `` are intended to configure the gitlab.com pipeline. The other variables are intended to configure the internal pipeline.

### Internal (gitlabinternal) configuration

| Variable       | Explanation  |
| :------------- | :----------: | 
| PC_RUN_TEST | Turn unit tests on or off | 
| PC_ANALYSIS_MAKEFILE | Makefile sahnity check |
| PC_ANALYSIS_TREE | Directory structure sahnity check. |
| PC_DOC_CHECK | Generate doxygen documentation |
| PC_PACKAGE_DEPS | Dependencies needed to build debian packages (=build dependencies) |

### External (gitlab.com) configuration

| Variable       | Explanation  |
| :------------- | :----------: | 
| BUILD_DEPS | Dependencies needed to build the component | 
| TEST_DEPS | Extra dependencies needed by the unit test |
| BUILD_TARGET | Name of the debian packages that will be generated. Default the opensource name of the component. |
| PC_DOC_GEN | Generate doxygen documentation |
| PC_CHECK_UNIT_TEST | Turn unit tests on or off |
| PC_PAGES: "off" | Publish the test results of doxygen documentation on gitlab pages. Enable this if you either enabled `PC_CHECK_UNIT_TEST` or `PC_DOC_GEN` |

## Run baf

When everything is configured, you should run baf to renew all files maintained by baf.

1. Set a (gitlab api key)[https://gitlab.com/soft.at.home/-/profile/personal_access_tokens] as environment variable:

    ```bash
    export GITLAB_API_KEY = PUT_YOUR_KEY_HERE
    ```

1. Download the latest baf docker 

    ```bash
    docker pull nexusinternal.rd.softathome.com:5000/baf:latest
    docker run --rm -e GITLAB_API_KEY=$GITLAB_API_KEY --dns 192.168.16.10 --dns 192.168.16.11 -v $(pwd):/amx nexusinternal.rd.softathome.com:5000/baf:latest /amx
    ```

## Remove this README

If everything looks like you expect, you can remove this readme. You can rerun baf and a new `README.md` for your component should appear:

```bash
docker run --rm -e GITLAB_API_KEY=$GITLAB_API_KEY --dns 192.168.16.10 --dns 192.168.16.11 -v $(pwd):/amx nexusinternal.rd.softathome.com:5000/baf:latest /amx
```
